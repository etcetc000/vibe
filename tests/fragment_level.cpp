#include "../fx.cpp"
#include <cstdio>
using opxy::i32;
static i32 mem[2][vibe::used_words], left[64], right[64], params[2][8];
static vibe::State state[2];
int main() {
    for (unsigned n = 0; n < 2; ++n) {
        vibe::initialize(state[n]);
        params[n][1] = 1200000000;
        params[n][3] = 805306368;
        params[n][4] = 536870912;
        params[n][5] = 1800000000;
        params[n][7] = 1000000000;
        params[n][2] = n ? 2147483647 : 0;
    }
    unsigned long long energy[2] = {};
    for (unsigned block = 0; block < 6000; ++block) {
        for (unsigned n = 0; n < 2; ++n) {
            for (unsigned i = 0; i < 64; ++i)
                left[i] = right[i] = block < 1300 ? (((block*64+i)/96%2) ? 67108864 : -67108864) : 0;
            vibe::process(state[n], {mem[n],vibe::used_words}, {1200,0,true}, left, right, params[n]);
            if (block >= 5300) for (unsigned i = 0; i < 64; ++i) {
                const long long x = left[i] / 1024;
                energy[n] += static_cast<unsigned long long>(x*x);
            }
        }
    }
    if (!energy[0] || energy[1]*100 < energy[0]*45) {
        std::puts("Continuous fragments attenuated the held tape too much"); return 1;
    }
    return 0;
}
