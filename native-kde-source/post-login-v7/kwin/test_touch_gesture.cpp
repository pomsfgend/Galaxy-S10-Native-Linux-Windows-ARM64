#include "touch_gesture_state.h"
#include <cassert>
#include <iostream>
using namespace touchpad_like;
static bool has(Result const&r,Action a){for(auto x:r.out)if(x.action==a)return true;return false;}
int main(){const Context normal{true,42},other{true,43},native{false,0};
 {State s;assert(!s.down(1,{0,0},0,native).consume);assert(!s.move(1,{0,99},10,normal).consume);assert(!s.up(1,12,normal).consume);}
 {State s;assert(s.down(1,{0,0},0,normal).out.empty());auto up=s.up(1,50,normal);assert(has(up,Action::Click));assert(s.down(2,{1,1},100,normal).out.empty());assert(has(s.up(2,120,normal),Action::Click));}
 {State s;s.down(1,{0,100},0,normal);auto a=s.move(1,{0,80},70,normal);assert(has(a,Action::Scroll)&&!has(a,Action::DragPress));assert(a.out.back().p.y==20);assert(has(s.up(1,90,normal),Action::ScrollStop));}
 {State s;s.down(1,{0,0},0,normal);auto a=s.move(1,{20,20},500,normal);assert(has(a,Action::DragPress)&&has(a,Action::DragMove));assert(has(s.up(1,600,normal),Action::DragRelease));}
 {State s;s.down(1,{0,0},0,normal);s.up(1,50,normal);s.down(1,{0,0},100,normal);auto a=s.move(1,{20,0},120,normal);assert(!has(a,Action::DragPress));a=s.move(1,{40,0},451,normal);assert(has(a,Action::DragPress));assert(has(s.up(1,500,normal),Action::DragRelease));}
 {State s;s.down(1,{0,0},0,normal);s.up(1,50,normal);s.down(1,{0,0},100,normal);s.move(1,{20,0},120,normal);auto a=s.up(1,130,normal);assert(!has(a,Action::Click)&&!has(a,Action::DragPress));}
 {State s;s.down(1,{0,0},0,normal);s.move(1,{20,20},500,normal);auto a=s.down(2,{40,40},510,normal);assert(has(a,Action::CancelOwnedDrag));assert(s.up(1,520,normal).consume);assert(s.up(2,530,normal).consume);assert(s.down(3,{0,0},600,normal).consume);}
 {State s;s.down(1,{0,0},0,normal);auto a=s.move(1,{50,50},20,other);assert(!has(a,Action::Click)&&!has(a,Action::Scroll));assert(s.up(1,40,other).consume);}
 {State s;s.down(1,{0,0},0,normal);s.move(1,{20,20},500,normal);auto a=s.move(1,{40,40},510,native);assert(has(a,Action::CancelOwnedDrag)&&!has(a,Action::DragMove));assert(s.up(1,520,native).consume);}
 {State s;s.down(1,{0,0},0,normal);s.move(1,{20,0},80,normal);assert(has(s.cancel(),Action::ScrollStop));assert(!s.cancel().consume);}
 {State s;s.down(1,{0,0},0,normal);assert(!has(s.tick(449,normal),Action::DragPress));assert(has(s.tick(450,normal),Action::DragPress));assert(has(s.move(1,{30,10},460,normal),Action::DragMove));assert(has(s.up(1,500,normal),Action::DragRelease));}
 {State s;s.down(1,{0,0},0,normal);s.up(1,50,normal);s.down(2,{1,1},150,normal);assert(!has(s.tick(450,normal),Action::DragPress));assert(has(s.tick(451,normal),Action::DragPress));assert(has(s.move(2,{50,3},500,normal),Action::DragMove));assert(has(s.up(2,510,normal),Action::DragRelease));}
 {State s;s.down(1,{0,0},0,normal);s.up(1,50,normal);s.down(2,{1,1},150,normal);assert(!has(s.tick(200,normal),Action::DragPress));assert(has(s.up(2,210,normal),Action::Click));}
 {State s;s.down(1,{0,0},0,normal);s.tick(500,normal);auto a=s.cancel();assert(has(a,Action::CancelOwnedDrag));assert(!has(s.tick(600,native),Action::DragPress));}
 {State s;s.down(1,{0,0},0,native);assert(!s.tick(500,native).consume);assert(!s.up(1,510,native).consume);}
 std::cout<<"PASS 15 gesture/cancellation scenarios including stationary long/double-hold and release, purely synthetic\n";
}
