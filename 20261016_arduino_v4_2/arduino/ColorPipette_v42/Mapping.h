#pragma once
#include <math.h>
#include <stdint.h>
namespace CP {
inline float clamp(float x,float a=0,float b=1){return x<a?a:(x>b?b:x);}
inline float wrap(float h){h=fmodf(h,360);return h<0?h+360:h;}
inline float delta(float a,float b){return wrap(a-b+180)-180;}
struct Color{float h,s,l,c;};
inline Color rgb(float r,float g,float b){float hi=fmaxf(r,fmaxf(g,b)),lo=fminf(r,fminf(g,b)),c=hi-lo,l=(hi+lo)/2,h=0,s=0;if(c>1e-9f){s=c/(1-fabsf(2*l-1));h=60*(hi==r?fmodf((g-b)/c,6):hi==g?(b-r)/c+2:(r-g)/c+4);}Color out={wrap(h),clamp(s),l,c};return out;}
// mode: 0 trace, 1 fixed low, 2 fixed high, 3 immutable reference.
struct Profile{float h,s,l,c,m,f,db,gain,tone,noise,a,effectiveS;uint8_t k,i,j,reason;bool valid,rangeLimit;uint32_t time;};
class Mapper{
public:
 Profile previous,reference;bool hasPrevious,hasReference;float lastHue;
 Mapper():hasPrevious(false),hasReference(false),lastHue(0){}
 void reset(){hasPrevious=false;lastHue=0;}
 void save(const Profile &p){reference=p;hasReference=true;}
 Profile map(Color color,uint8_t mode,uint32_t now){
  Profile p={};p.s=color.s;p.l=color.l;p.c=color.c;p.valid=p.s>=.05f&&p.c>=.03f;p.h=p.valid?wrap(color.h):lastHue;
  float candidates[2]={57+p.h/30,69+p.h/30};p.k=candidates[0]>=63?0:1;p.reason=0;float predicted=candidates[p.k];
  if(mode==1||mode==2){p.k=mode==2?1:0;p.reason=1;}
  else{
   const Profile* base=mode==3&&hasReference&&reference.valid?&reference:(mode==0&&hasPrevious&&uint32_t(now-previous.time)<=2500?&previous:0);
   if(base){float d=delta(p.h,base->h);if(fabsf(d)>120){p.k=base->k;p.reason=2;}else{
    predicted=base->m+d/30;float j0=fabsf(candidates[0]-predicted)+(base->k!=0?.35f:0),j1=fabsf(candidates[1]-predicted)+(base->k!=1?.35f:0);p.k=j0<j1?0:1;
    float j[2]={j0,j1};if(j[base->k]<=j[p.k]+.25f)p.k=base->k;
    p.reason=mode==3?4:3;p.rangeLimit=fabsf(candidates[p.k]-predicted)>2;
   }}else if(mode==3)p.reason=5;
  }
  if(!p.valid){if(hasPrevious&&mode!=1&&mode!=2)p.k=previous.k;p.reason=6;}
  p.m=candidates[p.k];p.f=440*powf(2,(p.m-69)/12);const float anchors[7]={0,30,60,120,240,270,360};p.i=0;while(p.i<5&&p.h>=anchors[p.i+1])p.i++;p.j=(p.i+1)%6;p.a=(p.h-anchors[p.i])/(anchors[p.i+1]-anchors[p.i]);
  p.effectiveS=p.s*clamp((p.c-.01f)/.04f);float d=sqrtf(p.effectiveS*p.effectiveS+(1-p.effectiveS)*(1-p.effectiveS));p.tone=p.effectiveS/d;p.noise=(1-p.effectiveS)/d;
  p.db=-30+18*clamp(p.l);p.gain=powf(10,p.db/20);p.time=now;if(p.valid){lastHue=p.h;previous=p;hasPrevious=true;}return p;
 }
};
}
