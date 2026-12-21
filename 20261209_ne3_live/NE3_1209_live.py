#!/usr/bin/env python3
"""Color Pipette NE3 prototype for macOS (Python 3.10+).

AiSee/BK7231U wire format documented by pedrodinisf/otoscope-viewer:
https://github.com/pedrodinisf/otoscope-viewer (MIT).
Independent implementation; hardware compatibility remains to be tested.
Install: python3 -m pip install numpy opencv-python sounddevice
Run: python3 NE3_1209_live.py [--demo] [--live] [--interface en0]
"""
import argparse
import colorsys
import platform
import secrets
import re
import socket
import subprocess
import tempfile
import threading
import time
import wave
from pathlib import Path

import cv2
import numpy as np

DISCOVERY = bytes.fromhex('eeffeeff 00000100 01000000')
START_PREFIX = bytes.fromhex('eeffeeff 02000400 01000200')
ACK = bytes.fromhex('eeffeeff 02000400 01000000')
RATE = 44100
WINDOW = 'Color Pipette | NE3'
# Fixed digital reference colors; camera white balance never changes these.
HUE_ANCHORS = (0, 30, 60, 120, 220, 250, 280)
REFERENCE_COLORS = tuple(
    (str(i+1), name, (deg/360, 1.0, .5))
    for i, (name, deg) in enumerate(zip(
        ('Red','Orange','Yellow','Green','Blue','Indigo','Violet'), HUE_ANCHORS))
) + (('8','White',(0.,0.,1.)), ('9','Gray 50%',(0.,0.,.5)),
     ('0','Black',(0.,0.,0.)))
REF_BY_KEY = {ord(key): (key,name,hsl) for key,name,hsl in REFERENCE_COLORS}
REF_RECTS = tuple((18+i*82, 603, 18+i*82+76, 687) for i in range(10))
CANVAS_W, CANVAS_H = 850, 760


def hue_step(h):
    # Circular nearest named hue, so all seven reference hues are distinct.
    deg = (h % 1) * 360
    return min(range(7), key=lambda i: abs((deg-HUE_ANCHORS[i]+180)%360-180))


def hsl_rgb(hsl):
    h,s,l = hsl
    return tuple(round(v*255) for v in colorsys.hls_to_rgb(h,l,s))


def reference_at(x, y):
    for ref, (x1,y1,x2,y2) in zip(REFERENCE_COLORS, REF_RECTS):
        if x1 <= x <= x2 and y1 <= y <= y2:
            return ref
    return None


def wifi_interface():
    if platform.system() != 'Darwin':
        return None
    try:
        out = subprocess.check_output(['networksetup', '-listallhardwareports'], text=True)
        match = re.search(r'Hardware Port: (?:Wi-Fi|AirPort)\s*\nDevice: (\S+)', out)
        return match.group(1) if match else None
    except (OSError, subprocess.SubprocessError):
        return None


class JpegAssembler:
    def __init__(self):
        self.buffer = None

    def feed(self, packet):
        if len(packet) <= 16 or packet.startswith(b'\xee\xff\xee\xff'):
            return None
        payload = packet[16:]
        start = payload.find(b'\xff\xd8')
        if start >= 0:
            self.buffer = bytearray(payload[start:])
        elif self.buffer is not None:
            self.buffer.extend(payload)
        if self.buffer is None:
            return None
        end = self.buffer.find(b'\xff\xd9')
        if end >= 0:
            jpg = bytes(self.buffer[:end + 2])
            self.buffer = None
            return jpg
        if len(self.buffer) > 2_000_000:
            self.buffer = None
        return None


class Camera:
    def __init__(self, ip, interface):
        self.ip, self.interface = ip, interface
        self.stop_event = threading.Event()
        self.lock = threading.Lock()
        self.frame, self.timestamp = None, 0.0
        self.status = 'Connecting...'
        self.thread = threading.Thread(target=self.run, daemon=True)

    def report(self, message):
        self.status = message
        print(message, flush=True)

    def start(self):
        self.thread.start()

    def close(self):
        self.stop_event.set()
        self.thread.join(timeout=2.5)

    def run(self):
        try:
            with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
                local_ip = '0.0.0.0'
                if self.interface:
                    if platform.system() != 'Darwin':
                        raise RuntimeError('--interface is supported on macOS only')
                    local_ip = subprocess.check_output(['ipconfig', 'getifaddr', self.interface], text=True).strip()
                    if not local_ip:
                        raise RuntimeError('Wi-Fi interface has no IPv4 address')
                    try:
                        sock.setsockopt(socket.IPPROTO_IP, 25, socket.if_nametoindex(self.interface))
                    except OSError as exc:
                        print('Interface binding unavailable; using source IP:', exc)
                sock.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 262144)
                sock.bind((local_ip, 0))
                port = sock.getsockname()[1]
                self.report(f'Local {local_ip}:{port} -> {self.ip}')
                sock.settimeout(0.25)
                sock.sendto(DISCOVERY, (self.ip, 10005))
                deadline = time.monotonic() + 1
                while time.monotonic() < deadline and not self.stop_event.is_set():
                    try:
                        data, addr = sock.recvfrom(65535)
                        if addr[0] == self.ip and data.startswith(DISCOVERY[:4]):
                            self.report('Discovery reply received')
                            break
                    except socket.timeout:
                        pass
                packet = START_PREFIX + port.to_bytes(2, 'little') + b'\x00\x00'
                assembler = JpegAssembler()
                last_frame, last_start, attempts = 0.0, 0.0, 0
                ack_received = False
                while not self.stop_event.is_set():
                    now = time.monotonic()
                    if now - last_frame > 3 and now - last_start >= 2:
                        if attempts >= 5:
                            raise RuntimeError('No video. Check Wi-Fi, IP and firmware compatibility.')
                        sock.sendto(packet, (self.ip, 10006))
                        attempts += 1
                        last_start = now
                        self.report(f'START {attempts}/5; waiting for video')
                    try:
                        data, addr = sock.recvfrom(65535)
                    except socket.timeout:
                        continue
                    if addr[0] != self.ip:
                        continue
                    if data.startswith(ACK):
                        if not ack_received:
                            self.report('START acknowledged; waiting for JPEG')
                        ack_received = True
                        continue
                    jpg = assembler.feed(data)
                    if jpg is None:
                        continue
                    frame = cv2.imdecode(np.frombuffer(jpg, dtype=np.uint8), cv2.IMREAD_COLOR)
                    if frame is None:
                        continue
                    if attempts or not last_frame:
                        self.report('Live video received')
                    last_frame = time.monotonic()
                    attempts = 0
                    with self.lock:
                        self.frame, self.timestamp = frame, last_frame
        except (OSError, RuntimeError, subprocess.SubprocessError, cv2.error) as exc:
            if not self.stop_event.is_set():
                self.report(f'Camera error: {exc}')

    def latest(self):
        with self.lock:
            return self.frame, self.timestamp


def preview_geometry(frame):
    h, w = frame.shape[:2]
    factor = min(480/w, 480/h)
    dw, dh = max(1, round(w*factor)), max(1, round(h*factor))
    return 18+(480-dw)//2, 65+(480-dh)//2, dw, dh


def preview_center(frame, x, y, clamp=False):
    left, top, dw, dh = preview_geometry(frame)
    if not clamp and not (left <= x < left+dw and top <= y < top+dh):
        return None
    return (float(np.clip((x-left+.5)/dw, 0, 1)),
            float(np.clip((y-top+.5)/dh, 0, 1)))


def sample_color(frame, roi, gains, center=(.5,.5)):
    height, width = frame.shape[:2]
    side = max(1, min(roi, height, width))
    x = int(np.clip(round(center[0]*width-side/2), 0, width-side))
    y = int(np.clip(round(center[1]*height-side/2), 0, height-side))
    patch = frame[y:y+side, x:x+side]
    raw = patch[:, :, ::-1].mean(axis=(0, 1))  # BGR -> RGB
    rgb = np.clip(raw * gains, 0, 255)
    h, l, s = colorsys.rgb_to_hls(*(rgb / 255))
    return raw, rgb, (h, s, l), (x, y, side)


def sonify(h, s, l, instrument='Flute', seconds=1.15):
    """Approximate synthesis, not a port of the existing SoundFont engine."""
    t = np.arange(int(RATE * seconds)) / RATE
    rng = np.random.default_rng(1209)  # repeatable noise for A/B comparisons
    # Seven named hue anchors, one major-scale octave.
    scale = (0, 2, 4, 5, 7, 9, 11)
    step = hue_step(h)
    f = 261.6256 * 2 ** (scale[step] / 12)
    harmonics = {'Flute': (1, .13, .06), 'Oboe': (1, .55, .32, .22),
                 'Clarinet': (1, .04, .40, .02, .15)}[instrument]
    tone = sum(a * np.sin(2 * np.pi * f * (i+1) * t) for i, a in enumerate(harmonics))
    tone /= sum(harmonics)
    noise = rng.normal(0, .32, len(t))
    noise = np.convolve(noise, np.ones(5) / 5, mode='same')
    env = np.minimum(t/.045, 1) * np.minimum((seconds-t)/.09, 1)
    # Low saturation: less pitched tone, more breath-like noise.
    melody = (np.sqrt(s) * tone + np.sqrt(1-s) * 2.2 * noise) * env
    # Suppress hue for achromatic colors.
    if s < .06 or l < .015 or l > .985:
        melody = 2.2 * noise * env * .25
    # Lightness: crossfade from bass drum to brighter snare-like attack.
    perc = np.zeros_like(t)
    for offset in (0, .52):
        u = t - offset
        mask = u >= 0
        v = u[mask]
        bass = np.sin(2*np.pi*(48*v + 35*(1-np.exp(-25*v))/25)) * np.exp(-12*v)
        snare = (.7*rng.normal(0, .65, len(v)) + .3*np.sin(2*np.pi*185*v)) * np.exp(-19*v)
        perc[mask] += ((1-l)*bass + l*snare) * np.minimum(v/.003, 1)
    audio = (.32 * melody + .24 * perc) * np.minimum((seconds-t)/.02, 1)
    return np.int16(np.clip(audio, -.85, .85) * 32767)


def write_wav(path, audio):
    with wave.open(str(path), 'wb') as file:
        file.setnchannels(1)
        file.setsampwidth(2)
        file.setframerate(RATE)
        file.writeframes(audio.astype('<i2').tobytes())


class Player:
    def __init__(self, directory):
        self.directory = Path(directory)
        self.process = None
        self.counter = 0

    def play(self, hsl, instrument):
        self.close()
        self.counter += 1
        path = self.directory / f'sample-{self.counter}.wav'
        write_wav(path, sonify(*hsl, instrument))
        try:
            self.process = subprocess.Popen(['/usr/bin/afplay', str(path)])
        except OSError:
            print('afplay unavailable. Audio is saved at:', path)

    def close(self):
        if self.process is not None and self.process.poll() is None:
            self.process.terminate()
            try:
                self.process.wait(timeout=1)
            except subprocess.TimeoutExpired:
                self.process.kill()
                self.process.wait()
        self.process = None
        for path in self.directory.glob('sample-*.wav'):
            path.unlink(missing_ok=True)


class LiveSynth:
    """Continuous version of the existing HSL mapping; phase and envelopes persist."""
    def __init__(self):
        self.rng = np.random.default_rng(1209)
        self.phase = 0.0
        self.beat = 0
        self.period = round(.52 * RATE)
        self.freq = 261.6256
        self.tone_gain = self.noise_gain = self.level = 0.0
        self.light = .5
        self.harmonics = np.zeros(5)
        self.noise_history = np.zeros(4)

    def ramp(self, name, target, n, tau=.025):
        old = getattr(self, name)
        alpha = 1 - np.exp(-n / (RATE * tau))
        new = old + (target - old) * alpha
        setattr(self, name, new)
        return np.linspace(old, new, n, endpoint=True)

    def render(self, target, n):
        if n <= 0:
            return np.empty(0, np.float32)
        if target is None:
            desired_f, tone, noise, light, level = self.freq, 0., 0., self.light, 0.
            harmonics = self.harmonics
        else:
            (h,s,l), instrument = target
            h,s,l = h%1, float(np.clip(s,0,1)), float(np.clip(l,0,1))
            scale = (0,2,4,5,7,9,11)
            desired_f = 261.6256 * 2**(scale[hue_step(h)]/12)
            values = {'Flute':(1,.13,.06), 'Oboe':(1,.55,.32,.22),
                      'Clarinet':(1,.04,.40,.02,.15)}[instrument]
            harmonics = np.zeros(5)
            harmonics[:len(values)] = np.array(values)/sum(values)
            tone, noise = np.sqrt(s), np.sqrt(1-s)*2.2
            if s < .06 or l < .015 or l > .985:
                tone, noise = 0., .55
            light, level = l, 1.
        # Smooth changes in pitch, timbre, and loudness to avoid clicks.
        f = self.ramp('freq',desired_f,n)
        tg = self.ramp('tone_gain',tone,n)
        ng = self.ramp('noise_gain',noise,n)
        l = self.ramp('light',light,n)
        gain = self.ramp('level',level,n,.015)
        weights = self.ramp('harmonics',harmonics,n)
        phase = self.phase + 2*np.pi*np.cumsum(f)/RATE
        self.phase = float(phase[-1] % (2*np.pi))
        melody = sum(weights[:,i]*np.sin((i+1)*phase) for i in range(5)) * tg
        raw = np.concatenate((self.noise_history,self.rng.normal(0,.32,n)))
        self.noise_history = raw[-4:].copy()
        melody += ng*np.convolve(raw,np.ones(5)/5,mode='valid')
        v = ((self.beat+np.arange(n)) % self.period)/RATE
        self.beat = (self.beat+n) % self.period
        bass = np.sin(2*np.pi*(48*v+35*(1-np.exp(-25*v))/25))*np.exp(-12*v)
        snare = (.7*self.rng.normal(0,.65,n)+.3*np.sin(2*np.pi*185*v))*np.exp(-19*v)
        percussion = ((1-l)*bass+l*snare)*np.minimum(v/.003,1)
        return np.clip((.32*melody+.24*percussion)*gain,-.85,.85).astype(np.float32)


class LivePlayer:
    """One output stream. Reference/Space/P temporarily override live sound."""
    def __init__(self):
        self.synth = LiveSynth()
        self.target = None
        self.request = None
        self.seen = None
        self.sample = None
        self.offset = 0
        self.stream = None
        self.last = 0.
        self.playing_sample = False
        self.audio_status = None

    def start(self):
        import sounddevice as sd  # optional for manual-only users
        self.stream = sd.OutputStream(samplerate=RATE,channels=1,dtype='float32',
                                      blocksize=512,latency='low',callback=self.callback)
        try:
            self.stream.start()
        except Exception:
            self.stream.close()
            self.stream = None
            raise

    def set_target(self,hsl,instrument):
        self.target = None if hsl is None else (tuple(hsl),instrument)

    def play(self,hsl,instrument):
        pcm = sonify(*hsl,instrument).astype(np.float32)/32768
        self.request = (pcm,)  # unique immutable request; callback owns offset

    def cancel(self):
        self.request = (None,)

    def callback(self,outdata,frames,time_info,status):
        if status:
            self.audio_status = str(status)
        request = self.request
        changed = request is not self.seen
        if changed:
            self.seen = request
            self.sample = None if request is None else request[0]
            self.offset = 0
            self.synth = LiveSynth()
        out = np.empty(frames,np.float32)
        count = 0
        if self.sample is not None:
            count = min(frames,len(self.sample)-self.offset)
            out[:count] = self.sample[self.offset:self.offset+count]
            self.offset += count
            if self.offset >= len(self.sample):
                self.sample = None
        if count < frames:
            out[count:] = self.synth.render(self.target,frames-count)
        if changed and frames:
            k = min(128,frames)
            mix = np.linspace(0,1,k,dtype=np.float32)
            out[:k] = self.last*(1-mix)+out[:k]*mix
        self.playing_sample = self.sample is not None
        self.last = float(out[-1]) if frames else self.last
        outdata[:,0] = out

    def close(self):
        if self.stream is not None:
            try:
                self.stream.stop()
            finally:
                self.stream.close()
                self.stream = None


def random_demo_rgb(previous=None):
    # Uniform 8-bit RGB; not a balanced psychophysical stimulus set.
    while True:
        rgb = tuple(secrets.randbelow(256) for _ in range(3))
        if rgb != previous:
            return rgb


def demo_frame(index, random_rgb=None):
    colors = [(230,35,35), (240,135,35), (240,220,35), (40,175,80),
              (35,100,220), (110,60,185), (125,125,125), (65,80,100),
              (170,195,225), (245,245,245)]
    return np.full((480,480,3), (random_rgb if random_rgb is not None else colors[index % len(colors)])[::-1], np.uint8)


def text(image, value, x, y, size=.55, color=(225,225,225)):
    cv2.putText(image, value, (x,y), cv2.FONT_HERSHEY_SIMPLEX, size, color, 1, cv2.LINE_AA)


def render(frame, result, status, instrument, roi, calibrated, demo,
           last_play='None', last_ref=None, last_sample=None, hidden=False, live=False, live_override=False):
    canvas = np.full((CANVAS_H, CANVAS_W, 3), 25, dtype=np.uint8)
    text(canvas, 'COLOR PIPETTE / NE3', 18, 29, .74)
    text(canvas, status[:105], 18, 52, .45, (160,205,175))
    cv2.rectangle(canvas,(610,8),(831,40),(55,100,65) if live else (55,55,55),-1)
    text(canvas, 'L: LIVE '+('ON' if live else 'OFF')+(' (paused)' if live_override else ''), 620, 29, .56)
    if frame is not None:
        h, w = frame.shape[:2]
        left, top, dw, dh = preview_geometry(frame)
        fx, fy = dw/w, dh/h
        preview = (np.full((dh,dw,3), 70, np.uint8) if hidden
                   else cv2.resize(frame, (dw,dh)))
        if result is not None:
            raw, rgb, hsl, (x,y,side) = result
            p1 = (round(x*fx), round(y*fy))
            p2 = (max(p1[0],round((x+side)*fx)-1), max(p1[1],round((y+side)*fy)-1))
            cv2.rectangle(preview, p1, p2, (0,0,0), 4)
            cv2.rectangle(preview, p1, p2, (255,255,255), 1)
            cv2.drawMarker(preview, ((p1[0]+p2[0])//2,(p1[1]+p2[1])//2), (255,255,255), cv2.MARKER_CROSS, 12, 1)
        canvas[top:top+dh,left:left+dw] = preview
    else:
        text(canvas, 'Waiting for camera...', 85, 295, .7)
    px = 520
    if hidden:
        text(canvas, 'UNKNOWN COLOR', px, 110, .8)
        text(canvas, 'Space: sample and listen', px, 145)
        text(canvas, 'P: replay last input', px, 173)
        text(canvas, 'H: reveal color', px, 201)
    elif result is not None:
        _, rgb, (h,s,l), _ = result
        r,g,b = np.round(rgb).astype(int)
        canvas[74:163,px:830] = (b,g,r)
        text(canvas, f'#{r:02X}{g:02X}{b:02X}', px, 192, .8)
        text(canvas, f'RGB  {r}, {g}, {b}', px, 219)
        for i, (label,val,formatted) in enumerate((('Hue',h,f'{h*360:.1f} deg' if s>=.06 else 'undefined'),
                ('Saturation',s,f'{s*100:.1f}%'),('Lightness',l,f'{l*100:.1f}%'))):
            yy = 259+i*65
            text(canvas, f'{label}: {formatted}', px, yy)
            cv2.rectangle(canvas,(px,yy+10),(830,yy+18),(60,60,60),-1)
            cv2.rectangle(canvas,(px,yy+10),(px+round(310*val),yy+18),(180,180,180),-1)
    else:
        text(canvas, 'No fresh color sample', px, 110)
    text(canvas, f'Instrument: {instrument} (F/O/C)', px, 470)
    text(canvas, f'ROI: {roi} x {roi} px (+/-)', px, 495)
    text(canvas, 'White balance: '+('custom' if calibrated else 'off'), px, 520)
    if demo:
        text(canvas, 'R: random | N: next | H: hide/reveal', px, 545, .43)
    cv2.line(canvas, (18,555),(830,555),(75,75,75),1)
    text(canvas, 'REFERENCE COLORS  |  click or press 1-9 / 0', 18, 584, .57)
    for ref, (x1,y1,x2,y2) in zip(REFERENCE_COLORS, REF_RECTS):
        key,name,hsl = ref
        rgb = hsl_rgb(hsl)
        selected = key == last_ref
        cv2.rectangle(canvas,(x1,y1),(x2,y2),(240,240,240) if selected else (75,75,75),2 if selected else 1)
        cv2.rectangle(canvas,(x1+4,y1+4),(x2-4,y1+44),rgb[::-1],-1)
        text(canvas, key, x1+6, y1+60, .50)
        text(canvas, name, x1+6, y1+77, .40)
    text(canvas, 'Last played: '+last_play, 18, 710, .48)
    if last_sample is not None and not hidden:
        rgb = hsl_rgb(last_sample)
        cv2.rectangle(canvas,(570,696),(595,713),rgb[::-1],-1)
        text(canvas, 'Last input  #%02X%02X%02X'%rgb, 604, 710, .44)
    text(canvas, 'L: live toggle | SPACE: sample | P: replay | F/O/C: instrument', 18, 730, .47)
    text(canvas, 'W: white balance | S: reset WB | drag ROI | +/-: size | M: center | Q: quit', 18, 749, .45)
    return canvas


def self_test():
    a = JpegAssembler()
    frame = demo_frame(4)
    ok, data = cv2.imencode('.jpg', frame)
    assert ok
    data = data.tobytes()
    result = None
    for pos in range(0, len(data), 500):
        result = a.feed(b'\x00'*16+data[pos:pos+500])
    assert result == data
    raw, rgb, (h,s,l), _ = sample_color(np.full((20,20,3),(0,0,255),np.uint8), 10, np.ones(3))
    assert np.allclose(rgb,[255,0,0]) and np.allclose([h,s,l],[0,1,.5])
    audio = sonify(h,s,l)
    assert len(audio) == int(1.15*RATE) and audio.dtype == np.int16
    with tempfile.TemporaryDirectory() as tmp:
        write_wav(Path(tmp)/'test.wav', audio)
        with wave.open(str(Path(tmp)/'test.wav')) as f:
            assert f.getframerate() == RATE
    assert render(frame,sample_color(frame,25,np.ones(3)),'TEST','Flute',25,False,True).shape == (CANVAS_H,CANVAS_W,3)
    assert [hue_step(ref[2][0]) for ref in REFERENCE_COLORS[:7]] == list(range(7))
    assert hue_step(359/360) == 0
    assert len(REF_BY_KEY) == 10
    for ref,(x1,y1,x2,y2) in zip(REFERENCE_COLORS, REF_RECTS):
        assert reference_at((x1+x2)//2,(y1+y2)//2) == ref
        assert REF_BY_KEY[ord(ref[0])] == ref
        a = sonify(*ref[2])
        assert a.dtype == np.int16 and np.any(a)
        assert np.array_equal(a,sonify(*ref[2]))
    assert reference_at(0,0) is None
    assert hsl_rgb(REFERENCE_COLORS[8][2]) == (128,128,128)
    # Movable ROI, non-square preview coordinates, edge clamping and hidden UI.
    split = np.zeros((100,200,3), np.uint8)
    split[:,:100] = (0,0,255)
    split[:,100:] = (255,0,0)
    left,top,dw,dh = preview_geometry(split)
    for frac,expected in ((.25,[255,0,0]),(.75,[0,0,255])):
        point = preview_center(split, left+int(dw*frac), top+dh//2)
        assert np.allclose(sample_color(split,25,np.ones(3),point)[1],expected)
    assert preview_center(split,0,0) is None
    assert sample_color(split,25,np.ones(3),(0,0))[3] == (0,0,25)
    assert sample_color(split,25,np.ones(3),(1,1))[3] == (175,75,25)
    assert preview_center(split,-100,999,clamp=True) == (0.,1.)
    rgb = random_demo_rgb((0,0,0))
    assert rgb != (0,0,0) and all(0<=v<=255 for v in rgb)
    assert tuple(demo_frame(0,rgb)[0,0,::-1]) == rgb
    f1,f2 = demo_frame(0,(255,0,0)),demo_frame(0,(0,0,255))
    def masked(f):
        result = sample_color(f,25,np.ones(3))
        return render(f,result,'TEST','Flute',25,False,True,last_sample=result[2],hidden=True)
    assert np.array_equal(masked(f1),masked(f2))
    live = LivePlayer()
    live.set_target(REFERENCE_COLORS[0][2],'Flute')
    block = np.zeros((512,1),np.float32)
    for _ in range(25):
        live.callback(block,512,None,None)
    assert np.any(block) and np.isfinite(block).all()
    live.set_target(REFERENCE_COLORS[1][2],'Flute')
    for _ in range(20):
        live.callback(block,512,None,None)
    assert abs(live.synth.freq-261.6256*2**(2/12))<1
    live.play(REFERENCE_COLORS[2][2],'Flute')
    live.callback(block,512,None,None)
    assert live.playing_sample
    live.callback(block,512,None,None)
    expected = sonify(*REFERENCE_COLORS[2][2]).astype(np.float32)/32768
    assert np.array_equal(block[:,0],expected[512:1024])
    for _ in range(110):
        live.callback(block,512,None,None)
    assert not live.playing_sample and np.any(block)
    live.set_target(None,'Flute')
    for _ in range(50):
        live.callback(block,512,None,None)
    assert np.max(np.abs(block)) < 1e-7
    live.play(REFERENCE_COLORS[3][2],'Flute')
    live.callback(block,512,None,None)
    live.cancel()
    live.callback(block,512,None,None)
    assert not live.playing_sample
    assert render(frame,sample_color(frame,25,np.ones(3)),'TEST','Flute',25,False,True,live=True).shape == (CANVAS_H,CANVAS_W,3)
    print('PASS: continuous synthesis, pitch update, reference override, auto resume, stale mute and cancel (simulated callback).')
    print('PASS: random demo color, hidden UI, movable ROI and edge clamping.')
    print('PASS: JPEG assembly, RGB/HSL, WAV, UI rendering, all ten references, distinct hue steps and repeatable audio (no hardware test).')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--ip', default='192.168.1.1', help='NE3 device IPv4')
    parser.add_argument('--interface', default=None, help='macOS Wi-Fi interface; auto-detected by default')
    parser.add_argument('--demo', action='store_true', help='use test colors instead of camera')
    parser.add_argument('--live', action='store_true', help='start in continuous audio mode')
    parser.add_argument('--self-test', action='store_true', help='test processing without GUI or camera')
    args = parser.parse_args()
    if args.self_test:
        self_test()
        return
    cam = None if args.demo else Camera(args.ip,args.interface or wifi_interface())
    roi, index, instrument = 25, 0, 'Flute'
    center = (.5,.5)
    random_rgb = None
    hidden = False
    gains = np.ones(3)
    last_play, last_ref, last_sample = 'None', None, None
    pending_clicks = []
    pending_live = False
    displayed_frame = None
    dragging = False
    def on_mouse(event,x,y,flags,param):
        nonlocal center, dragging, pending_live
        if event == cv2.EVENT_LBUTTONDOWN:
            if 610 <= x <= 831 and 8 <= y <= 40:
                pending_live = True
                dragging = False
                return
            ref = reference_at(x,y)
            if ref is not None:
                pending_clicks.append(ref)
                dragging = False
            elif displayed_frame is not None:
                point = preview_center(displayed_frame,x,y)
                if point is not None:
                    center = point
                    dragging = True
        elif event == cv2.EVENT_MOUSEMOVE and dragging and displayed_frame is not None:
            if flags & cv2.EVENT_FLAG_LBUTTON:
                center = preview_center(displayed_frame,x,y,clamp=True)
            else:
                dragging = False
        elif event == cv2.EVENT_LBUTTONUP:
            if dragging and displayed_frame is not None:
                center = preview_center(displayed_frame,x,y,clamp=True)
            dragging = False
    with tempfile.TemporaryDirectory(prefix='colorpipette-') as tmp:
        player = Player(tmp)
        live = None
        def toggle_live():
            nonlocal live, last_play, last_ref
            if live is not None:
                live.close()
                live = None
                last_play = 'Live mode off'
                print(last_play,flush=True)
                return
            player.close()
            candidate = LivePlayer()
            try:
                candidate.start()
            except Exception as exc:
                print('Cannot start live audio:',exc,flush=True)
                print('Install sounddevice and check the default output device.',flush=True)
                last_play = 'Live audio unavailable (see terminal)'
                return
            live = candidate
            last_play, last_ref = 'Continuous input', None
            print('Live mode on',flush=True)
        def play_sample(hsl):
            (live if live is not None else player).play(hsl,instrument)
        def cancel_sample():
            if live is not None:
                live.set_target(None,instrument)
                live.cancel()
            else:
                player.close()
        try:
            cv2.namedWindow(WINDOW, cv2.WINDOW_AUTOSIZE)
            cv2.setMouseCallback(WINDOW,on_mouse)
            if cam:
                cam.start()
            if args.live:
                toggle_live()
            while True:
                frame, timestamp = (demo_frame(index,random_rgb),time.monotonic()) if args.demo else cam.latest()
                fresh = frame is not None and time.monotonic()-timestamp < 2
                displayed_frame = frame
                result = sample_color(frame,roi,gains,center) if fresh else None
                status = 'DEMO MODE - no camera' if args.demo else cam.status
                if not fresh and frame is not None:
                    status = 'STALE VIDEO - '+status
                if live is not None:
                    live.set_target(result[2] if result is not None else None,instrument)
                    if live.audio_status:
                        status += ' | audio: '+live.audio_status
                display_play = last_play
                if live is not None and not live.playing_sample and live.request is live.seen:
                    display_play = 'Continuous input' if fresh else 'Live: waiting for fresh video'
                cv2.imshow(WINDOW,render(frame,result,status,instrument,roi,not np.allclose(gains,1),args.demo,display_play,last_ref,last_sample,hidden,live is not None,live is not None and live.playing_sample))
                key = cv2.waitKey(30) & 0xff
                if key in (27,ord('q')) or cv2.getWindowProperty(WINDOW,cv2.WND_PROP_VISIBLE)<1:
                    break
                if pending_live or key == ord('l'):
                    pending_live = False
                    toggle_live()
                    continue
                ref = REF_BY_KEY.get(key)
                if pending_clicks:
                    ref = pending_clicks[-1]
                    pending_clicks.clear()
                if ref is not None:
                    last_ref,name,hsl = ref
                    play_sample(hsl)
                    last_play = f'Reference {last_ref}: {name}'
                    print(last_play,'HSL:',hsl,flush=True)
                elif key == 32:
                    if fresh:
                        result = sample_color(frame,roi,gains,center)
                        last_sample = result[2]
                        play_sample(last_sample)
                        last_play, last_ref = 'Live input', None
                        if not hidden:
                            print('Sample RGB:',np.round(result[1]).astype(int),'HSL:',last_sample,flush=True)
                        else:
                            print('Unknown input sampled',flush=True)
                    else:
                        print('No fresh camera sample. Reference colors remain available.',flush=True)
                elif key == ord('p') and last_sample is not None:
                    play_sample(last_sample)
                    last_play, last_ref = 'Last input replay', None
                elif key == ord('w') and result is not None:
                    raw = result[0]
                    if np.min(raw)<15 or np.max(raw)>250:
                        print('White balance rejected: use a well-lit white reference without clipping.')
                    else:
                        gains = np.clip(np.mean(raw)/raw,.5,2)
                        print('White balance gains:',gains)
                elif key == ord('s') or (not args.demo and key == ord('r')):
                    gains = np.ones(3)
                    print('White balance reset',flush=True)
                elif key == ord('m'):
                    center = (.5,.5)
                elif args.demo and key == ord('h'):
                    hidden = not hidden
                elif args.demo and key == ord('r'):
                    previous = tuple(int(v) for v in frame[0,0,::-1])
                    random_rgb = random_demo_rgb(previous)
                    hidden = True
                    last_sample, last_ref = None, None
                    last_play = 'None - new unknown color'
                    cancel_sample()
                elif key in (ord('+'),ord('=')):
                    roi = min(roi+10,151)
                elif key in (ord('-'),ord('_')):
                    roi = max(roi-10,5)
                elif key in (ord('f'),ord('o'),ord('c')):
                    instrument = {ord('f'):'Flute',ord('o'):'Oboe',ord('c'):'Clarinet'}[key]
                elif args.demo and key == ord('n'):
                    index += 1
                    random_rgb = None
                    hidden = False
                    last_sample, last_ref = None, None
                    last_play = 'None - new demo color'
                    cancel_sample()
        finally:
            if live is not None:
                live.close()
            player.close()
            if cam and cam.thread.is_alive():
                cam.close()
            cv2.destroyAllWindows()


if __name__ == '__main__':
    main()
