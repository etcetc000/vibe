#include "../fx.cpp"
#include <cstdio>
#include <cstring>
using namespace opxy;
static i32 mem[vibe::used_words], tape[vibe::layer_base+vibe::layer_frames],l[64],r[64],p[8];static vibe::State s;
static i32 opt(unsigned i){return static_cast<i32>((static_cast<unsigned long long>(2*i+1)*2147483647u)/8);}
static void block(int n){for(int k=0;k<n;k++){for(int i=0;i<64;i++)l[i]=r[i]=((k*64+i)/80%2?1:-1)*268435456;vibe::process(s,{mem,vibe::used_words},{1200,0,true},l,r,p);}}
int main(){vibe::initialize(s);p[3]=opt(3);block(200);if(s.captured||s.ring_valid){puts("empty hold recorded");return 1;}p[3]=opt(2);block(2400);if(!s.captured||!s.layer_valid){puts("overdub did not record");return 1;}p[3]=opt(3);block(1);std::memcpy(tape,mem,sizeof(tape));auto length=s.loop_length,layer=s.layer_valid;block(500);if(std::memcmp(tape,mem,sizeof(tape))||!s.captured||length!=s.loop_length||layer!=s.layer_valid){puts("hold changed tape");return 1;}p[3]=opt(2);block(500);if(!s.captured||std::memcmp(tape,mem,sizeof(tape))==0){puts("overdub failed to resume");return 1;}p[3]=opt(0);block(1);if(s.captured||s.ring_valid){puts("off failed to clear");return 1;}return 0;}
