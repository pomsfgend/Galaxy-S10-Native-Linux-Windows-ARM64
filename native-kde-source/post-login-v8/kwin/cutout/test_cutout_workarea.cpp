// SPDX-License-Identifier: BSD-2-Clause
#include "cutout_workarea.h"
#include <cassert>
#include <iostream>
using namespace KWin::CutoutWorkarea;
int main(){
 auto p=[](Rotation r,Box s,Box d){return plan(true,true,2.25,1440,3040,s,d,r);};
 auto a=p(Rotation::Normal,{0,0,640,1351.1},{0,0,640,1305.1});assert(a&&near(a->y,68)&&near(a->h,1237.1));
 auto b=p(Rotation::Rotate180,{0,0,640,1351.1},{0,46,640,1305.1});assert(b&&near(b->y,46)&&near(b->h,1237.1));
 auto c=p(Rotation::Rotate270,{0,0,1351.1,640},{0,46,1351.1,594});assert(c&&near(c->x,68)&&near(c->w,1283.1));
 auto d=p(Rotation::Rotate90,{0,0,1351.1,640},{0,0,1351.1,594});assert(d&&near(d->x,0)&&near(d->w,1283.1));
 assert(!p(Rotation::Rotate270,{0,0,1351.1,640},{0,0,1351.1,594}));
 assert(!p(Rotation::Rotate270,{0,0,1351.1,640},{0,92,1351.1,548}));
 assert(!p(Rotation::Normal,{0,0,800,1689},{0,0,800,1643}));
 assert(!plan(true,true,1.8,1440,3040,{0,0,640,1351.1},{0,0,640,1305.1},Rotation::Normal));
 assert(!plan(true,false,2.25,1440,3040,{0,0,640,1351.1},{0,0,640,1305.1},Rotation::Normal));
 assert(!plan(false,true,2.25,1440,3040,{0,0,640,1351.1},{0,0,640,1305.1},Rotation::Normal));
 assert(!plan(true,true,2.25,1080,2280,{0,0,640,1351.1},{0,0,640,1305.1},Rotation::Normal));
 std::cout<<"PASS 4 rotations, 7 invalid profile/dock guards\n";
}