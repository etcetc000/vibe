#include "../fx.cpp"
#include <cstdio>
using opxy::i32;
static i32 mem[2][vibe::used_words], l[2][64], r[2][64], p[2][12];
static vibe::State state[2];
int main() {
 for (int n=0;n<2;++n) { vibe::initialize(state[n]); p[n][4]=536870911; p[n][5]=n ? 2147483647 : 0; for(int i=0;i<64;++i) l[n][i]=r[n][i]=67108864; vibe::process(state[n],{mem[n],vibe::used_words},{1200,0,true},l[n],r[n],p[n]); }
 if(l[0][63] < 60000000 || l[1][63] > 10000 || l[1][63] < -10000) {std::printf("dry fade failed: %d %d\n",l[0][63],l[1][63]);return 1;} return 0;
}
