#pragma once
#include <cmath>
#include "Settings.h"

namespace lab {
struct Pair { float x, y; };
inline float length(Pair a) { return sqrtf(a.x*a.x+a.y*a.y); }
inline Pair minus(Pair a, Pair b) { return {a.x-b.x, a.y-b.y}; }
inline float dot(Pair a, Pair b) { return a.x*b.x+a.y*b.y; }

// Two labelled tilts establish the screen basis without assuming sensor signs.
struct Tilt {
    Pair zero{}, right{}, down{}, value{};
    int stage = 0;
    bool capture(Pair raw) {
        if (stage == 0) {
            if (!(length(raw) < 0.16f)) return false;
            zero = raw;
        } else {
            Pair d = minus(raw,zero);
            float n = length(d);
            if (!(n > 0.24f && n < 0.92f)) return false;
            Pair axis = {d.x/n,d.y/n};
            if (stage == 1) right = axis;
            else {
                if (fabsf(dot(axis,right)) > 0.32f) return false;
                // Remove the small component along the first pose.
                down = {-right.y,right.x};
                if (dot(axis,down)<0) down = {-down.x,-down.y};
            }
        }
        ++stage;
        return true;
    }
    static float bounded(float a) {
        return fabsf(a)<deadBand ? 0.f : fmaxf(-0.8f,fminf(a,0.8f));
    }
    Pair filter(Pair raw) {
        Pair d = minus(raw,zero);
        value.x += smoothing*(bounded(dot(d,right))-value.x);
        value.y += smoothing*(bounded(dot(d,down))-value.y);
        return value;
    }
};
}
