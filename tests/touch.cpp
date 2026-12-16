#include "Water.h"
#include <cassert>
#include <cstdio>
using lab::Water;
Water tray;

static void verifyFlat() {
    for (int k=0; k<Water::N; ++k) {
        assert(tray.h[k]==1.f && tray.u[k]==0.f && tray.v[k]==0.f);
    }
}

int main() {
    tray.reset();
    verifyFlat();
    const int x=Water::W/2, y=Water::H/2, k=y*Water::W+x;
    tray.ripple(1,y);
    tray.ripple(Water::W-2,y);
    tray.ripple(x,1);
    tray.ripple(x,Water::H-2);
    verifyFlat();
    tray.ripple(x,y);
    assert(tray.h[k]>1.f && tray.h[k+2]<1.f && tray.h[k+4]==1.f);
    for (int i=0; i<12; ++i) tray.step({0,0});
    assert(fabsf(tray.h[k+4]-1.f)>0.001f);
    double total=0;
    for (float depth: tray.h) {
        assert(std::isfinite(depth) && depth>=0.f);
        total+=depth;
    }
    assert(fabs(total-Water::N)<0.01);
    tray.reset();
    verifyFlat();
    puts("PASS: ignored borders, ripple propagation, conserved volume, reset");
}
