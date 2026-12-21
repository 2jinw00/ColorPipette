#!/usr/bin/env python3
"""Record Color Pipette serial CSV and diagnostic events. pip install pyserial"""
import argparse,csv,time
from pathlib import Path
import serial
p=argparse.ArgumentParser();p.add_argument('--port',required=True,help='COM3 or /dev/cu.usbserial-*');p.add_argument('--out',default='colorpipette.csv');p.add_argument('--seconds',type=float,default=60);p.add_argument('--command',action='append',default=[],help='Optional command after reset, e.g. --command L. No commands sent by default.')
a=p.parse_args();target=Path(a.out);events=target.with_suffix('.events.txt')
header='ms,mode,source,R_Hz,G_Hz,B_Hz,H,S,L,chroma,register,midi,Hz,anchor_alpha,tone_coeff,noise_coeff,gain_dB,hue_valid,range_limit,reason'
with serial.Serial(a.port,115200,timeout=.25) as port,target.open('w',newline='',encoding='utf-8') as f,events.open('w',encoding='utf-8') as e:
 f.write(header+'\n');time.sleep(2) # Opening USB serial commonly resets Uno/Nano.
 for c in a.command:port.write((c+'\n').encode('ascii'));time.sleep(.15)
 until=time.monotonic()+a.seconds;n=0
 try:
  while time.monotonic()<until:
   line=port.readline().decode('utf-8',errors='replace').strip()
   if not line:continue
   if line.startswith('#'):e.write(line+'\n');print(line)
   elif line.startswith('ms,'):continue
   else:
    row=next(csv.reader([line]))
    if len(row)==20 and row[0].isdigit():f.write(line+'\n');f.flush();n+=1
    else:e.write('# UNPARSED '+line+'\n')
 except KeyboardInterrupt:pass
 finally:
  # Do not toggle M (unknown state); stop live by reset? No hidden commands.
  print(f'{n} rows saved to {target}; diagnostics: {events}')
