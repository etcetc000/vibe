#include "display.h"
namespace vibe {
inline void display_reset(DisplayState& state) { state.header.reset(); state.serial=0; }
inline void display(DisplayState& state, const opxy::draw::TelemetryInput& input, Frame& frame) {
    using namespace opxy; using namespace opxy::draw;
    const char* const titles[8]={"Vibe Prm","Loop Spd","Fragment","Looper","Vibe","Loop Vol","Spread","Length"};
    const char* const loop[] = {"off","auto","dub","hold"};
    const char* const effect[] = {"rev","dly","grab","phase","flang","chor"};
    char values[8][header_capacity];
    for (u32 i=0;i<8;++i) header_amount(values[i],header_capacity,input.slots[i]);
    const u32 mode=(static_cast<u32>(input.slots[3]) >> 16)*4 >> 15;
    const u32 fx=(static_cast<u32>(input.slots[4]) >> 16)*6 >> 15;
    copy(values[3],header_capacity,loop[mode<4?mode:3]);
    copy(values[4],header_capacity,effect[fx<6?fx:5]);
    page_header(state.header,input,frame,titles,values,4);
    if (++state.serial==0) ++state.serial;
    for(u32 j=0;j<4;++j) frame.paths[j].key=state.serial;
    const u32 count=input.audio_count>=122?input.audio_words[120]:0;
    const bool recording=input.audio_count>=122 && input.audio_words[121];
    const i32 scale=870+static_cast<i32>((static_cast<u32>(input.slots[5])>>21)*300/1024);
    u32 max_peak=64;
    if(input.audio_count>=122) for(u32 i=0;i<120;++i)
        if(i*33076/120<count && input.audio_words[i]>max_peak) max_peak=input.audio_words[i];
    for (u32 i=0;i<60;++i) {
        u32 peak=input.audio_count>=122?input.audio_words[i*2]:0;
        if(input.audio_count>=122 && input.audio_words[i*2+1]>peak) peak=input.audio_words[i*2+1];
        i32 h=static_cast<i32>((peak*100u)/max_peak); h=h*scale/1024;
        if(h>110) h=110;
        if (i*33076/60>=count) h=0; else if(h<2)h=2;
        const u32 section=i/15, pos=(i%15)*4; auto& path=frame.paths[section];
        const i32 x=-55*unit+static_cast<i32>((i%15)*111*unit/15);
        path.points[pos]={x,0}; path.points[pos+1]={x,-h*unit/2};
        path.points[pos+2]={x,h*unit/2}; path.points[pos+3]={x,0};
    }
    for(u32 j=0;j<4;++j) place(frame,j,(74+111*j)*unit,115*unit,unit,recording?1:0,stroke);
    place(frame,12,0,0,unit,recording?3:2,stroke);
    const i32 cursor=18+static_cast<i32>((662+(static_cast<u32>(input.slots[7])>>16)*32414/32768)*444/33076);
    place(frame,13,cursor*unit,175*unit,unit,0,fill_and_stroke);
    for (u32 i=0;i<4;++i) { if (i==mode) place(frame,14+i,444*unit,60*unit,unit,0,keep); else hide(frame,14+i); }
}
}
