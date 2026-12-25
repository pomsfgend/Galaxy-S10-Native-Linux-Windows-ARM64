#include "touchdoubletapstate.h"
#include <cassert>
#include <string>
#include <iostream>
int main() {
    TouchDoubleTapState<std::string> s;
    assert(!s.tap("A",0,0,100,400,20));
    assert(s.tap("A",3,4,500,400,20));
    assert(!s.tap("A",0,0,501,400,20)); // third does not activate
    assert(!s.tap("B",0,0,502,400,20));
    assert(!s.tap("B",21,0,503,400,20));
    assert(!s.tap("B",21,0,904,400,20));
    assert(s.tap("B",21,0,905,400,20));
    assert(!s.tap("B",0,0,1000,400,20)); s.clear();
    assert(!s.tap("B",0,0,1001,400,20));
    assert(!s.tap("B",0,0,900,400,20));
    assert(!s.tap("B",0,0,901,0,20));
    assert(!s.tap("B",0,0,902,400,-1));
    std::cout << "PASS: 12 double-tap state assertions\n";
}
