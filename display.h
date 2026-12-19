#pragma once
#include <opxy/audio_transport.hpp>
#include <opxy/page_header.hpp>
namespace vibe {
using Frame = opxy::draw::LargeFrame<4,60,18,16,4,0,15>;
struct DisplayState { opxy::draw::PageHeader header; opxy::u32 serial; };
}
