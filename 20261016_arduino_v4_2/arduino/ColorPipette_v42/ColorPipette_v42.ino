/* Color Pipette v4.2 / MIT / 2026-10-16
   Open this folder's .ino in Arduino IDE. Serial Monitor: 115200, Newline.
   TCS3200 20% output is counted on hardware Timer1 / D5; no pulseIn.
   Calibration must be captured on YOUR assembled sensor at fixed distance/lighting.
*/
#include <Arduino.h>
#include <SoftwareSerial.h>
#include <EEPROM.h>
#include <avr/io.h>
#include <stddef.h>
#include "Mapping.h"
#include "Config.h"
#if !defined(__AVR_ATmega328P__) || F_CPU != 16000000L
#error "Select classic ATmega328P Uno R3 or Nano, 16 MHz. Timer1 pin D5 is required."
#endif
SoftwareSerial midi(MIDI_UNUSED_RX,MIDI_TX);
CP::Mapper mapper;
CP::Profile current;
struct Calibration {uint32_t magic;float black[3],white[3];uint16_t crc;};
Calibration cal;
bool blackSet=false,whiteSet=false,haveCurrent=false,live=false,muted=false,sounding=false,requestSample=false,demo=false;
float playingNoise=0;
uint8_t mode=0,note=69;unsigned long started=0,nextMeasure=0,lastDrum=0;
char command[64];uint8_t commandN=0;bool overflowLine=false;
void send2(uint8_t a,uint8_t b){midi.write(a);midi.write(b);}
void send3(uint8_t a,uint8_t b,uint8_t c){midi.write(a);midi.write(b);midi.write(c);}
void cc(uint8_t ch,uint8_t n,uint8_t v){send3(0xB0|ch,n,v);}
void panic(){for(uint8_t ch=0;ch<2;ch++){cc(ch,120,0);cc(ch,123,0);}cc(9,120,0);sounding=false;}
uint16_t checksum(const Calibration &c){const uint8_t* p=(const uint8_t*)&c;uint16_t x=0xFFFF;for(size_t i=0;i<offsetof(Calibration,crc);i++){x^=p[i];for(uint8_t k=0;k<8;k++)x=(x&1)?(x>>1)^0xA001:x>>1;}return x;}
bool validCalibration(){for(uint8_t k=0;k<3;k++)if(!isfinite(cal.white[k])||!isfinite(cal.black[k])||cal.black[k]<0||cal.white[k]>125000||cal.white[k]-cal.black[k]<50)return false;return true;}
void saveCal(){if(blackSet&&whiteSet&&validCalibration()){cal.magic=0x43503432;cal.crc=checksum(cal);EEPROM.put(0,cal);Serial.println(F("# CAL_SAVED"));}else Serial.println(F("# CAL_INCOMPLETE_OR_SPAN_LT_50Hz"));}
float countFrequency(uint8_t s2,uint8_t s3){
 digitalWrite(SENSOR_S2,s2);digitalWrite(SENSOR_S3,s3);delay(3);
 // Settle after switching, then count rising edges on external T1 input.
 TCCR1B=0;TCNT1=0;TIFR1=_BV(TOV1);unsigned long a=micros();
 TCCR1B=_BV(CS12)|_BV(CS11)|_BV(CS10); // T1 external rising edge
 delay(GATE_MS);TCCR1B=0;unsigned long dt=micros()-a;uint16_t count=TCNT1;
 if(TIFR1&_BV(TOV1))return NAN;return count*1000000.0f/dt;
}
bool readRaw(float* f){f[0]=countFrequency(LOW,LOW);f[1]=countFrequency(HIGH,HIGH);f[2]=countFrequency(LOW,HIGH);for(uint8_t k=0;k<3;k++)if(!isfinite(f[k])||f[k]>125000)return false;return true;}
float srgb(float x){x=CP::clamp(x);return x<=.0031308f?12.92f*x:1.055f*powf(x,1/2.4f)-.055f;}
bool readColor(CP::Color &out,float* raw){if(!readRaw(raw)||raw[0]+raw[1]+raw[2]<1)return false;if(!blackSet||!whiteSet||!validCalibration())return false;float v[3],x[3];for(uint8_t k=0;k<3;k++)v[k]=(raw[k]-cal.black[k])/(cal.white[k]-cal.black[k]);for(uint8_t k=0;k<3;k++){x[k]=COLOR_MATRIX[k][3];for(uint8_t j=0;j<3;j++)x[k]+=COLOR_MATRIX[k][j]*v[j];x[k]=ENCODE_SENSOR_SRGB?srgb(x[k]):CP::clamp(x[k]);}out=CP::rgb(x[0],x[1],x[2]);return true;}
void captureCalibration(bool isWhite){panic();live=false;demo=false;float total[3]={0,0,0},raw[3];for(uint8_t i=0;i<8;i++){if(!readRaw(raw)){Serial.println(F("# CAL_ERROR"));return;}for(uint8_t k=0;k<3;k++)total[k]+=raw[k]/8;}
 for(uint8_t k=0;k<3;k++){if(isWhite)cal.white[k]=total[k];else cal.black[k]=total[k];}
 if(isWhite)whiteSet=true;else blackSet=true;mapper.reset();mapper.hasReference=false;haveCurrent=false;saveCal();Serial.print(F("# RAW_HZ "));for(uint8_t k=0;k<3;k++){Serial.print(total[k],2);Serial.print(' ');}Serial.println();}
// MIDI controller curve is an engineering approximation, NOT calibrated dBFS/SPL.
uint8_t amplitudeCC(float amp){return (uint8_t)CP::clamp(roundf(127*sqrtf(CP::clamp(amp))),0,127);}
void initMIDI(){midi.begin(31250);midi.stopListening();pinMode(AUDIO_RESET,OUTPUT);digitalWrite(AUDIO_RESET,LOW);delay(20);digitalWrite(AUDIO_RESET,HIGH);delay(150);
 for(uint8_t ch=0;ch<2;ch++){cc(ch,0,0x79);cc(ch,7,127);cc(ch,10,64);cc(ch,91,0);cc(ch,101,0);cc(ch,100,0);cc(ch,6,2);cc(ch,38,0);cc(ch,101,127);cc(ch,100,127);}
 cc(9,0,0x78);cc(9,7,127);cc(9,10,64);cc(9,91,0);panic();}
void playProfile(const CP::Profile &p){panic();playingNoise=p.noise;if(muted)return;const uint8_t gm[2][6]={{42,43,71,70,57,58},{40,41,72,73,56,60}};
 note=(uint8_t)roundf(p.m);int bend=(int)roundf(8192+(p.m-note)*4096);bend=constrain(bend,0,16383);float d=sqrtf((1-p.a)*(1-p.a)+p.a*p.a);
 for(uint8_t ch=0;ch<2;ch++){uint8_t i=ch?p.j:p.i;float w=(ch?p.a:1-p.a)/d;send2(0xC0|ch,gm[p.k][i]);send3(0xE0|ch,bend&127,(bend>>7)&127);cc(ch,11,amplitudeCC(MASTER_GAIN*p.gain*p.tone*w*INSTRUMENT_TRIM[p.k][i]));if(p.tone*w>.0001f)send3(0x90|ch,note,100);}
 cc(9,11,amplitudeCC(MASTER_GAIN*p.gain*p.noise*DRUM_TRIM));if(p.noise>.0001f)send3(0x99,42,100);started=millis();lastDrum=started;sounding=true;}
void logProfile(const CP::Profile &p,const float* raw){Serial.print(millis());Serial.print(',');Serial.print(mode);Serial.print(',');Serial.print(demo?F("demo"):F("sensor"));Serial.print(',');for(uint8_t k=0;k<3;k++){if(raw)Serial.print(raw[k],2);Serial.print(',');}Serial.print(p.h,3);Serial.print(',');Serial.print(p.s,5);Serial.print(',');Serial.print(p.l,5);Serial.print(',');Serial.print(p.c,5);Serial.print(',');Serial.print(p.k);Serial.print(',');Serial.print(p.m,4);Serial.print(',');Serial.print(p.f,3);Serial.print(',');Serial.print(p.a,5);Serial.print(',');Serial.print(p.tone,5);Serial.print(',');Serial.print(p.noise,5);Serial.print(',');Serial.print(p.db,3);Serial.print(',');Serial.print(p.valid);Serial.print(',');Serial.print(p.rangeLimit);Serial.print(',');Serial.println(p.reason);}
void measure(){panic();float raw[3];CP::Color c;if(!readColor(c,raw)){haveCurrent=false;mapper.reset();Serial.println(F("# NO_VALID_MEASUREMENT: calibrate W/B; check wiring, distance, light"));nextMeasure=millis()+PERIOD_MS;return;}current=mapper.map(c,mode,millis());haveCurrent=true;demo=false;playProfile(current);logProfile(current,raw);nextMeasure=millis()+PERIOD_MS-130;}
void storeRef(){if(haveCurrent){mapper.save(current);Serial.println(F("# REFERENCE_SAVED"));}else Serial.println(F("# MEASURE_FIRST"));}
void printCalibration(){Serial.print(F("# CAL_VALID="));Serial.println(blackSet&&whiteSet&&validCalibration());for(uint8_t i=0;i<3;i++){Serial.print(F("# channel,black_Hz,white_Hz: "));Serial.print(i);Serial.print(',');Serial.print(cal.black[i],3);Serial.print(',');Serial.println(cal.white[i],3);}}
void help(){Serial.println(F("# W=white B=black X=erase K=cal-info L=toggle-live S=sample R=save-ref P=play-ref C=clear-ref M=mute U=reset-context O0..3=mode T H S L=demo(0..360,0..100,0..100) ?=help"));Serial.println(F("ms,mode,source,R_Hz,G_Hz,B_Hz,H,S,L,chroma,register,midi,Hz,anchor_alpha,tone_coeff,noise_coeff,gain_dB,hue_valid,range_limit,reason"));}
void handle(char* line){char c=toupper(line[0]);if(c=='W'||c=='B'){captureCalibration(c=='W');return;}if(c=='X'){panic();live=false;blackSet=whiteSet=false;cal.magic=0;EEPROM.put(0,cal);mapper.reset();mapper.hasReference=false;haveCurrent=false;Serial.println(F("# CAL_ERASED"));}
 else if(c=='K')printCalibration();else if(c=='L'){live=!live;demo=false;nextMeasure=millis();panic();Serial.println(live?F("# LIVE_ON"):F("# LIVE_OFF"));}
 else if(c=='S'){live=false;requestSample=true;}else if(c=='R')storeRef();else if(c=='P'){live=false;if(mapper.hasReference){playProfile(mapper.reference);Serial.println(F("# REFERENCE_REPLAY"));}else Serial.println(F("# NO_REFERENCE"));}
 else if(c=='C'){mapper.hasReference=false;Serial.println(F("# REFERENCE_CLEARED"));}else if(c=='M'){muted=!muted;panic();Serial.println(muted?F("# MUTED"):F("# UNMUTED"));}
 else if(c=='U'){mapper.reset();Serial.println(F("# CONTEXT_RESET"));}
 else if(c=='O'&&line[1]>='0'&&line[1]<='3'){mode=line[1]-'0';mapper.reset();Serial.print(F("# MODE="));Serial.println(mode);}
 else if(c=='T'){char* q=strtok(line+1," ,");float v[3];uint8_t i=0;bool ok=true;while(q&&i<3){char* end;v[i++]=strtod(q,&end);if(*end)ok=false;q=strtok(NULL," ,");}if(!ok||i!=3||q||!isfinite(v[0])||!isfinite(v[1])||!isfinite(v[2])||v[0]<0||v[0]>360||v[1]<0||v[1]>100||v[2]<0||v[2]>100){Serial.println(F("# INVALID_T: e.g. T 358 100 50"));return;}live=false;demo=true;CP::Color x={CP::wrap(v[0]),v[1]/100,v[2]/100,(1-fabsf(2*v[2]/100-1))*v[1]/100};current=mapper.map(x,mode,millis());haveCurrent=true;playProfile(current);logProfile(current,0);}
 else if(c=='?')help();}
void serialInput(){while(Serial.available()){char c=Serial.read();if(c=='\r')continue;if(c=='\n'){if(!overflowLine&&commandN){command[commandN]=0;handle(command);}else if(overflowLine)Serial.println(F("# COMMAND_TOO_LONG"));commandN=0;overflowLine=false;}else if(commandN<sizeof(command)-1)command[commandN++]=c;else overflowLine=true;}}
struct Button{uint8_t pin;bool stable,raw;unsigned long changed,down;};
Button buttons[3]={{BUTTON_SAMPLE,HIGH,HIGH,0,0},{BUTTON_REFERENCE,HIGH,HIGH,0,0},{BUTTON_MUTE,HIGH,HIGH,0,0}};
void pollButtons(){for(uint8_t i=0;i<3;i++){Button &b=buttons[i];bool v=digitalRead(b.pin);unsigned long now=millis();if(v!=b.raw){b.raw=v;b.changed=now;}if(now-b.changed<30||b.stable==v)continue;b.stable=v;if(!v)b.down=now;else{bool longPress=now-b.down>=1200;
 if(i==0){if(longPress){live=!live;demo=false;nextMeasure=now;panic();}else{live=false;requestSample=true;}}
 if(i==1){live=false;if(longPress&&mapper.hasReference)playProfile(mapper.reference);else if(!longPress)storeRef();}
 if(i==2){muted=!muted;panic();}
 }}}
void setup(){Serial.begin(115200);pinMode(SENSOR_OUT,INPUT);pinMode(SENSOR_S0,OUTPUT);pinMode(SENSOR_S1,OUTPUT);pinMode(SENSOR_S2,OUTPUT);pinMode(SENSOR_S3,OUTPUT);digitalWrite(SENSOR_S0,HIGH);digitalWrite(SENSOR_S1,LOW);TCCR1A=0;TCCR1B=0;TIMSK1=0;for(uint8_t i=0;i<3;i++)pinMode(buttons[i].pin,INPUT_PULLUP);initMIDI();EEPROM.get(0,cal);blackSet=whiteSet=cal.magic==0x43503432&&cal.crc==checksum(cal)&&validCalibration();if(!blackSet)memset(&cal,0,sizeof(cal));help();printCalibration();}
void loop(){serialInput();pollButtons();unsigned long now=millis();if(sounding&&now-started>=SOUND_MS){panic();}if(sounding&&playingNoise>.0001f&&now-lastDrum>=80){send3(0x99,42,100);lastDrum=now;}if(requestSample||(!sounding&&live&&(long)(now-nextMeasure)>=0)){requestSample=false;measure();}}
