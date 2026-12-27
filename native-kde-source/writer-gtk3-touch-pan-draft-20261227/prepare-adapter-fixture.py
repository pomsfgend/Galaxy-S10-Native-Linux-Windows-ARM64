from pathlib import Path
r=Path(__file__).parent
p=r/'candidate-source/sw/source/uibase/docvw/edtwin.cxx';s=p.read_text()
def extract(first,last):
 a=s.index(first);b=s.index(last,a);return s[a:b]
methods=extract('bool SwEditWin::S10Pan(','void SwEditWin::MouseButtonDown(')
down=extract('void SwEditWin::MouseButtonDown(', '    SwWrtShell &rSh = m_rView.GetWrtShell();')+'    ++nativeDown;\n}\n'
move=extract('void SwEditWin::MouseMove(', '    MouseEvent rMEvt(_rMEvt);')+'    ++nativeMove;\n}\n'
up=extract('void SwEditWin::MouseButtonUp(', '    if (comphelper::LibreOfficeKit::isActive())')+'    ++nativeUp;\n}\n'
head=r'''
#include <cassert>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <optional>
#include <vector>
#include <iostream>
struct Point{int x=0,y=0;int X()const{return x;}int Y()const{return y;}};
struct MouseEvent{Point p;bool direct=true,left=true;int clicks=1,modifier=0;bool IsDirectTouch()const{return direct;}bool IsLeft()const{return left;}int GetModifier()const{return modifier;}int GetClicks()const{return clicks;}Point GetPosPixel()const{return p;}};
enum class GestureEventPanType{Begin,Update,End};enum class PanningOrientation{Vertical};enum class CommandEventId{GesturePan};
struct CommandGesturePanData{double x,y;GestureEventPanType type;double offset;PanningOrientation orient;CommandGesturePanData(double a,double b,GestureEventPanType c,double d,PanningOrientation e):x(a),y(b),type(c),offset(d),orient(e){}};
struct CommandEvent{const CommandGesturePanData* data;CommandEvent(Point,CommandEventId,bool,const CommandGesturePanData* d):data(d){}};
struct View{bool accept=true;std::vector<CommandGesturePanData> calls;bool HandleGesturePanCommand(const CommandEvent&e){calls.push_back(*e.data);return accept;}};
namespace comphelper{struct LibreOfficeKit{static bool isActive(){return false;}};}
template<class T> struct VclPtr{explicit VclPtr(T*){}};
struct SwEditWin{std::optional<MouseEvent> m_aS10PendingTouch;Point m_aS10TouchOrigin;bool m_bS10TouchPan=false,m_bS10TouchReplay=false,m_bMBPressed=false,m_bInsDraw=false,m_bInsFrame=false,m_bIsInDrag=false,m_bIsRowDrag=false,m_bObjectSelect=false,m_bLockInput=false;View m_rView;int nativeDown=0,nativeMove=0,nativeUp=0;bool isDisposed()const{return false;}float GetDPIScaleFactor()const{return 1;}bool S10Pan(GestureEventPanType,double);void S10CancelTouch();void MouseButtonDown(const MouseEvent&);void MouseMove(const MouseEvent&);void MouseButtonUp(const MouseEvent&);};
'''
tail=r'''
int main(){
 unsetenv("SAL_S10_WRITER_TOUCH_PAN");{SwEditWin w;w.MouseButtonDown({{0,0}});w.MouseMove({{0,20}});w.MouseButtonUp({{0,20}});assert(w.nativeDown==1&&w.nativeMove==1&&w.nativeUp==1&&w.m_rView.calls.empty());}
 setenv("SAL_S10_WRITER_TOUCH_PAN","1",1);
 {SwEditWin w;w.MouseButtonDown({{0,0},false});w.MouseMove({{0,20},false});w.MouseButtonUp({{0,20},false});assert(w.nativeDown==1&&w.nativeMove==1&&w.nativeUp==1);}
 {SwEditWin w;w.MouseButtonDown({{10,10}});w.MouseMove({{12,13}});assert(!w.nativeDown&&!w.nativeMove);w.MouseButtonUp({{12,13}});assert(w.nativeDown==1&&w.nativeUp==1&&w.m_rView.calls.empty());}
 {SwEditWin w;w.MouseButtonDown({{10,20}});w.MouseMove({{11,8}});w.MouseMove({{11,0}});w.MouseButtonUp({{11,0}});auto&v=w.m_rView.calls;assert(v.size()==4&&v[0].type==GestureEventPanType::Begin&&v[0].offset==0&&v[1].offset==-12&&v[2].offset==-20&&v[3].type==GestureEventPanType::End);assert(v[1].x==10&&v[1].y==20&&!w.nativeDown&&!w.nativeMove&&!w.nativeUp);}
 {SwEditWin w;w.MouseButtonDown({{0,0}});w.MouseMove({{20,1}});w.MouseButtonUp({{20,1}});assert(w.nativeDown==1&&w.nativeMove==1&&w.nativeUp==1&&w.m_rView.calls.empty());}
 {SwEditWin w;w.m_rView.accept=false;w.MouseButtonDown({{0,0}});w.MouseMove({{1,20}});w.MouseButtonUp({{1,20}});assert(w.nativeDown==1&&w.nativeMove==1&&w.nativeUp==1&&w.m_rView.calls.size()==1);}
 {SwEditWin w;w.MouseButtonDown({{0,0},true,true,2});w.MouseMove({{0,20}});w.MouseButtonUp({{0,20}});assert(w.nativeDown==1&&w.nativeMove==1&&w.nativeUp==1&&w.m_rView.calls.empty());}
 {SwEditWin w;w.MouseButtonDown({{0,0}});w.S10CancelTouch();assert(!w.m_aS10PendingTouch&&!w.nativeDown);}
 {SwEditWin w;w.MouseButtonDown({{0,0}});w.MouseMove({{0,20}});w.S10CancelTouch();assert(w.m_rView.calls.back().type==GestureEventPanType::End&&!w.m_bS10TouchPan);}
 {SwEditWin w;w.m_bInsDraw=true;w.MouseButtonDown({{0,0}});assert(w.nativeDown==1&&!w.m_aS10PendingTouch);}
 std::cout<<"PASS 10 exact extracted Writer adapter method fixtures with stub native callbacks; full VCL not compiled\n";
}
'''
(r/'test-extracted-writer-adapter.cpp').write_text(head+methods+down+move+up+tail)
print('Extracted exact candidate methods plus deliberately separate host stubs')
