#pragma once
#include <cmath>
#include <cstdint>
#include <optional>
#include <set>
#include <vector>

// Pure gesture classifier. No device I/O, no process/window lookups or event
// injection. The future compositor adapter must validate context before every
// action and cancel owned input through ordinary KWin lifecycle on transition.
namespace touchpad_like {
struct Point { double x=0,y=0; };
enum class Action { Move, Click, Scroll, ScrollStop, DragPress, DragMove, DragRelease, CancelOwnedDrag };
struct Output { Action action; Point p; };
struct Result { bool consume=false; std::vector<Output> out; };
struct Context {
    bool ordinaryAdmitted=false; // false for lock/greeter/auth/OSK/unknown
    std::uint64_t target=0; // ephemeral compositor identity; never retained on disk
};
class State {
    enum class Phase { Idle, Native, Pending, Scroll, DragWait, Drag, Suppress };
    struct Previous { Point p; std::uint64_t target,time; };
    Phase phase=Phase::Idle;
    std::set<int> contacts;
    int primary=0;
    Point start,last;
    std::uint64_t downTime=0,target=0;
    std::optional<Previous> previous;
    bool second=false;
    double slop=10, tapDistance=20;
    std::uint64_t hold=450, doubleInterval=400;
    static double distance(Point a,Point b){return std::hypot(a.x-b.x,a.y-b.y);}
    static bool valid(Point p){return std::isfinite(p.x)&&std::isfinite(p.y);}
    bool admitted(Context c)const{return c.ordinaryAdmitted&&c.target&&c.target==target;}
    void finish(Result &r,bool normal){
        if(phase==Phase::Drag)r.out.push_back({normal?Action::DragRelease:Action::CancelOwnedDrag,last});
        else if(phase==Phase::Scroll)r.out.push_back({Action::ScrollStop,{}});
        phase=contacts.empty()?Phase::Idle:Phase::Suppress;
        previous.reset();
    }
public:
    Result down(int id,Point p,std::uint64_t t,Context c){
        if(!contacts.insert(id).second)return {phase!=Phase::Native,{}};
        if(phase==Phase::Native)return {};
        if(phase!=Phase::Idle){Result r{true,{}};finish(r,false);return r;}
        if(!c.ordinaryAdmitted||!c.target||!valid(p)){phase=Phase::Native;previous.reset();return {};}
        phase=Phase::Pending;primary=id;start=last=p;downTime=t;target=c.target;
        second=previous&&previous->target==target&&t>=previous->time&&t-previous->time<=doubleInterval&&distance(previous->p,p)<=tapDistance;
        if(!second)previous.reset();
        return {true,{}};
    }
    Result move(int id,Point p,std::uint64_t t,Context c){
        if(phase==Phase::Native||phase==Phase::Idle)return {};
        Result r{true,{}};
        if(phase==Phase::Suppress)return r;
        if(id!=primary||!contacts.count(id)||!admitted(c)||!valid(p)||t<downTime){finish(r,false);return r;}
        if(phase==Phase::Pending&&distance(start,p)>=slop){
            if(second||t-downTime>=hold){phase=Phase::DragWait;}
            else {phase=Phase::Scroll;previous.reset();r.out.push_back({Action::Move,start});}
        }
        if(phase==Phase::DragWait){
            // Avoid an ordinary double-click opening a file on the second
            // mouse press. Delay that drag press beyond the click interval.
            if(second&&previous&&t-previous->time<=doubleInterval){last=p;return r;}
            phase=Phase::Drag;previous.reset();r.out.push_back({Action::Move,start});r.out.push_back({Action::DragPress,start});
        }
        if(phase==Phase::Drag)r.out.push_back({Action::DragMove,p});
        else if(phase==Phase::Scroll){Point d{last.x-p.x,last.y-p.y};if(d.x||d.y)r.out.push_back({Action::Scroll,d});}
        last=p;return r;
    }
    Result tick(std::uint64_t t,Context c){
        if(phase==Phase::Idle||phase==Phase::Native)return {};
        Result r{true,{}};
        if(phase==Phase::Suppress||phase==Phase::Scroll||phase==Phase::Drag)return r;
        if(!admitted(c)||t<downTime){finish(r,false);return r;}
        const bool held=second?(previous&&t>=previous->time&&t-previous->time>doubleInterval):t-downTime>=hold;
        if((phase==Phase::Pending||phase==Phase::DragWait)&&held){
            // A stationary long press or second tap held beyond the ordinary
            // double-click interval becomes an owned pointer press. A quick
            // second tap remains an ordinary click on release.
            phase=Phase::Drag;previous.reset();r.out={{Action::Move,start},{Action::DragPress,start}};
            if(distance(start,last)>=slop)r.out.push_back({Action::DragMove,last});
        }
        return r;
    }
    Result up(int id,std::uint64_t t,Context c){
        if(!contacts.erase(id))return {phase!=Phase::Native&&phase!=Phase::Idle,{}};
        if(phase==Phase::Native){if(contacts.empty())phase=Phase::Idle;return {};}
        Result r{phase!=Phase::Idle,{}};
        if(phase==Phase::Suppress){if(contacts.empty())phase=Phase::Idle;return r;}
        if(phase==Phase::Idle)return r;
        if(id!=primary||!admitted(c)||t<downTime){finish(r,false);return r;}
        if(phase==Phase::Pending){r.out={{Action::Move,last},{Action::Click,last}};phase=Phase::Idle;
            if(second)previous.reset();else previous=Previous{last,target,t};}
        else finish(r,true);
        return r;
    }
    Result cancel(){
        if(phase==Phase::Native){contacts.clear();phase=Phase::Idle;previous.reset();return {};}
        Result r{phase!=Phase::Idle,{}};contacts.clear();finish(r,false);return r;
    }
};
}
