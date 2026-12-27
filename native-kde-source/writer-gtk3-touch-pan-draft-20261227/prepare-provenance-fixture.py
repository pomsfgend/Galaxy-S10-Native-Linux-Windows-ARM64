from pathlib import Path
r=Path(__file__).parent
p=r/'candidate-source/vcl/unx/gtk3/gtkframe.cxx';s=p.read_text();a=s.index('static bool s10DirectTouchSource(');b=s.index('gboolean GtkSalFrame::signalButton',a);gtk=s[a:b]
p=r/'candidate-source/vcl/source/window/winproc.cxx';s=p.read_text();a=s.index('MouseEventModifiers ImplGetMouseMoveMode(');b=s.index('static bool ImplHandleSalMouseLeave',a);modes=s[a:b]
assert 'nMode &= ~MouseEventModifiers::DIRECTTOUCH;' in s and 'aMEvt.SetDirectTouch(bDirectTouch);' in s
head=r'''
#include <cassert>
#include <iostream>
struct GdkDevice{int type;};struct GdkEvent{GdkDevice*device;};
constexpr int GDK_SOURCE_TOUCHSCREEN=5;
GdkDevice* gdk_event_get_source_device(const GdkEvent*e){return e->device;}
int gdk_device_get_source(GdkDevice*d){return d->type;}
enum class MouseEventModifiers{NONE=0,SIMPLEMOVE=1,DRAGMOVE=2,DRAGCOPY=4,SIMPLECLICK=0x100,SELECT=0x200,MULTISELECT=0x400,RANGESELECT=0x800,DIRECTTOUCH=0x1000};
MouseEventModifiers operator|(MouseEventModifiers a,MouseEventModifiers b){return MouseEventModifiers(int(a)|int(b));}
MouseEventModifiers& operator|=(MouseEventModifiers&a,MouseEventModifiers b){return a=a|b;}
struct SalMouseEvent{int mnCode=0,mnButton=0;bool mbDirectTouch=false;};
constexpr int MOUSE_LEFT=1,MOUSE_MIDDLE=2,MOUSE_RIGHT=4,KEY_MOD1=8,KEY_SHIFT=16;
'''
tail=r'''
int main(){GdkDevice finger{GDK_SOURCE_TOUCHSCREEN},mouse{1};GdkEvent t{&finger},m{&mouse},u{nullptr};
assert(s10DirectTouchSource(&t));assert(!s10DirectTouchSource(&m));assert(!s10DirectTouchSource(&u));assert(!s10DirectTouchSource(nullptr));
for(int c:{0,MOUSE_LEFT,MOUSE_LEFT|KEY_MOD1,MOUSE_LEFT|KEY_SHIFT}){SalMouseEvent a{c,MOUSE_LEFT,false},b{c,MOUSE_LEFT,true};assert(int(ImplGetMouseMoveMode(&b))==(int(ImplGetMouseMoveMode(&a))|0x1000));assert(int(ImplGetMouseButtonMode(&b))==(int(ImplGetMouseButtonMode(&a))|0x1000));}
std::cout<<"PASS 12 extracted GTK/VCL provenance assertions with host stubs; full VCL not compiled\n";}
'''
(r/'test-extracted-touch-provenance.cpp').write_text(head+gtk+modes+tail)
