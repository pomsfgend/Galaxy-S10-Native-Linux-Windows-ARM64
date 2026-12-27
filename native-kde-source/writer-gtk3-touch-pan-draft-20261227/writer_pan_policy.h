// SPDX-License-Identifier: MPL-2.0
// Isolated policy only; no VCL/GTK/Qt calls and no automatic deployment.
#pragma once
#include <cmath>
#include <cstdint>
namespace s10writer {
enum class Action { Native, Wait, Tap, PanBegin, PanUpdate, PanEnd, Cancel, SelectionBegin, SelectionUpdate, SelectionEnd };
struct Result { Action action; double offset=0; };
class PanPolicy {
    enum class State { Idle, Pending, Pan, Selection, Delegated };
    State state=State::Idle;
    double x0=0,y0=0;
    std::int64_t start=0;
    bool second=false;
    double threshold=10;
public:
    Result begin(bool writerDocument, bool directTouch, unsigned points, double x,double y,std::int64_t ms,bool secondTap,double dragThreshold) {
        state=State::Idle;
        if(!writerDocument||!directTouch||points!=1||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(dragThreshold)||dragThreshold<=0){ state=State::Delegated; return {Action::Native}; }
        x0=x;y0=y;start=ms;second=secondTap;threshold=dragThreshold;state=State::Pending;return {Action::Wait};
    }
    Result move(unsigned points,double x,double y,std::int64_t ms) {
        if(state==State::Delegated||state==State::Idle)return {Action::Native};
        if(points!=1||!std::isfinite(x)||!std::isfinite(y)||ms<start)return cancel();
        double dx=x-x0,dy=y-y0;
        if(state==State::Pan)return {Action::PanUpdate,dy};
        if(state==State::Selection)return {Action::SelectionUpdate};
        if(std::hypot(dx,dy)<threshold)return {Action::Wait};
        if(second){state=State::Selection;return {Action::SelectionBegin};}
        if(std::abs(dy)>std::abs(dx)){state=State::Pan;return {Action::PanBegin,dy};}
        state=State::Delegated;return {Action::Native};
    }
    Result end(double y,std::int64_t ms) {
        if(state==State::Pending&&ms<start)return cancel();
        State was=state;state=State::Idle;
        if(was==State::Pending)return {Action::Tap};
        if(was==State::Pan&&std::isfinite(y))return {Action::PanEnd,y-y0};
        if(was==State::Selection)return {Action::SelectionEnd};
        return {Action::Native};
    }
    Result cancel(){State was=state;state=State::Idle;return {was==State::Delegated||was==State::Idle?Action::Native:Action::Cancel};}
};
}
