#pragma once
#include <optional>
#include <cstdint>

template <class Identity> class TouchDoubleTapState {
public:
    void clear() { previous.reset(); }
    bool tap(const Identity &id, double x, double y, std::int64_t ms, int interval, int distance) {
        const bool compatible = previous && *previous == id && ms >= lastTime && ms - lastTime <= interval && interval > 0 && distance >= 0
              && (x-lastX)*(x-lastX) + (y-lastY)*(y-lastY) <= double(distance)*distance;
        if (compatible) { clear(); return true; }
        previous = id; lastX=x; lastY=y; lastTime=ms; return false;
    }
private:
    std::optional<Identity> previous;
    double lastX = 0, lastY = 0;
    std::int64_t lastTime = 0;
};
