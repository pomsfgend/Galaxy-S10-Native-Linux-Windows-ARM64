// SPDX-License-Identifier: BSD-2-Clause
#pragma once
#include <cmath>
#include <optional>
namespace KWin::CutoutWorkarea {
struct Box { double x,y,w,h; };
enum class Rotation { Normal, Rotate90, Rotate180, Rotate270 };
inline bool near(double a,double b) { return std::abs(a-b)<0.51; }
// A user-approved profile describes the verified 1440x3040 panel at 225%.
// A known 46 logical-pixel dock strut must already exist; do not modify it.
inline std::optional<Box> plan(bool enabled,bool exactOutput, double scale,int modeW,int modeH, Box screen,Box dockArea,Rotation rotation)
{
    if (!enabled || !exactOutput || !near(scale,2.25) || std::abs(scale-2.25)>0.001 || modeW!=1440 || modeH!=3040) return {};
    const bool portrait=rotation==Rotation::Normal || rotation==Rotation::Rotate180;
    if (!near(portrait?screen.w:screen.h,640) || std::abs((portrait?screen.h:screen.w)-3040.0/2.25)>1.0) return {};
    if (!near(dockArea.x,screen.x) || !near(dockArea.w,screen.w) || !near(dockArea.h,screen.h-46)) return {};
    const bool top=rotation==Rotation::Rotate180 || rotation==Rotation::Rotate270;
    if (!near(dockArea.y,screen.y+(top?46:0))) return {};
    constexpr double inset=68; // ceil(149 physical/2.25)+1, model from approved photo
    Box result=dockArea;
    switch (rotation) {
        case Rotation::Normal: result.y+=inset; result.h-=inset; break;
        case Rotation::Rotate180: result.h-=inset; break;
        case Rotation::Rotate270: result.x+=inset; result.w-=inset; break;
        case Rotation::Rotate90: result.w-=inset; break;
        default: return {};
    }
    if (!(result.w>0 && result.h>0)) return {};
    return result;
}
}
