#include "../fx.cpp"
#include "../display.cpp"
#include <cstdio>
using namespace opxy;
static i32 mem[vibe::used_words], l[64],r[64],p[8]; static u32 words[122]; static vibe::State s;
static i32 opt(unsigned i){return static_cast<i32>((static_cast<unsigned long long>(2*i+1)*2147483647u)/8);}
int main(){vibe::initialize(s);p[3]=opt(2);p[4]=536870911;AudioContext ctx(14,words,122);for(int b=0;b<600;b++){for(int i=0;i<64;i++)l[i]=r[i]=((b*64+i)/80%2?1:-1)*268435456;vibe::process(s,{mem,vibe::used_words},{1200,0,true},l,r,p,ctx);}bool nonzero=false;for(int i=0;i<120;i++)nonzero|=words[i]!=0;if(!nonzero||words[120]<1323||words[121]!=1){puts("recording telemetry missing");return 1;}p[3]=opt(3);for(int i=0;i<64;i++)l[i]=r[i]=0;vibe::process(s,{mem,vibe::used_words},{1200,0,true},l,r,p,ctx);if(words[121]){puts("hold is marked recording");return 1;}vibe::DisplayState ds={};vibe::display_reset(ds);draw::TelemetryInput in={};in.audio_count=122;for(int i=0;i<122;i++)in.audio_words[i]=words[i];for(int i=0;i<8;i++)in.slots[i]=p[i];for(int i=0;i<4;i++)in.shown[i]=i;vibe::Frame f={};vibe::display(ds,in,f);if(!draw::valid(f)){puts("invalid frame");return 1;}if(f.paths[0].points[2].y-f.paths[0].points[1].y<10*draw::unit){puts("waveform bar missing");return 1;}return 0;}
