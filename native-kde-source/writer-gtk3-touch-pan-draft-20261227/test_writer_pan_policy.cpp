#include "writer_pan_policy.h"
#include <cassert>
#include <iostream>
using namespace s10writer;
int main(){PanPolicy p;
assert(p.begin(false,true,1,0,0,0,false,10).action==Action::Native);
assert(p.begin(true,false,1,0,0,0,false,10).action==Action::Native);
assert(p.begin(true,true,2,0,0,0,false,10).action==Action::Native);
assert(p.begin(true,true,1,0,0,0,false,0).action==Action::Native);
assert(p.begin(true,true,1,0,0,0,false,10).action==Action::Wait);
assert(p.move(1,2,3,5).action==Action::Wait);
assert(p.end(3,10).action==Action::Tap);
assert(p.begin(true,true,1,0,0,100,false,10).action==Action::Wait);
auto a=p.move(1,1,-11,110);assert(a.action==Action::PanBegin&&a.offset==-11);
a=p.move(1,1,-20,120);assert(a.action==Action::PanUpdate&&a.offset==-20);
a=p.end(-30,130);assert(a.action==Action::PanEnd&&a.offset==-30);
assert(p.begin(true,true,1,0,0,200,true,10).action==Action::Wait);
assert(p.move(1,1,11,205).action==Action::SelectionBegin);
assert(p.move(1,4,20,210).action==Action::SelectionUpdate);
assert(p.end(20,215).action==Action::SelectionEnd);
assert(p.begin(true,true,1,0,0,300,false,10).action==Action::Wait);
assert(p.move(2,0,1,305).action==Action::Cancel);
assert(p.begin(true,true,1,0,0,400,false,10).action==Action::Wait);
assert(p.move(1,11,1,405).action==Action::Native);
assert(p.end(1,410).action==Action::Native);
assert(p.begin(true,true,1,0,0,500,false,10).action==Action::Wait);
assert(p.move(1,1,11,499).action==Action::Cancel);
std::cout<<"PASS 22 Writer-only/direct-touch policy assertions; adapter not integrated\n";
}
