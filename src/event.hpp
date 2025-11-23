#pragma  once

#include "common.hpp"

struct Event {
    enum Type { None, Close, Select, Rectangle, Circle, Triangle, 
                Color, LeftClickCanvas, RightClickCanvas, Drag } 
        type = None;
    Point pos;
};