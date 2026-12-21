#include <iostream>
#include <iomanip>
#include "../arduino/ColorPipette_v42/Mapping.h"
int main(){CP::Mapper m;float h,s,l;int mode,reset,ref;uint32_t t;std::cout<<std::setprecision(9);while(std::cin>>h>>s>>l>>mode>>t>>reset>>ref){if(reset)m.reset();CP::Color c={h,s,l,(1-fabsf(2*l-1))*s};auto p=m.map(c,mode,t);if(ref)m.save(p);std::cout<<p.h<<','<<p.k+0<<','<<p.m<<','<<p.f<<','<<p.a<<','<<p.tone<<','<<p.noise<<','<<p.gain<<','<<p.valid<<','<<p.rangeLimit<<'\n';}}
