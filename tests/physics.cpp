#include "Water.h"
#include <cassert>
#include <cstdio>
using namespace lab;
Water w;
double centre(bool vertical=false) {
    double mass=0, moment=0;
    for(int k=0;k<w.N;k++) {
        assert(std::isfinite(w.h[k]) && w.h[k]>=0);
        mass+=w.h[k];
        moment+=w.h[k]*(vertical ? k/w.W : k%w.W);
    }
    assert(fabs(mass-w.N)<0.12);
    return moment/mass;
}
int main() {
    Tilt t;
    assert(!t.capture({0.45f,0}));
    assert(t.capture({0,0}));
    assert(t.capture({0,-0.5f}));
    assert(!t.capture({0,-0.4f}));
    assert(t.capture({0.6f,0}));
    assert(t.filter({0,-0.55f}).x>0);
    assert(t.filter({0.6f,0}).y>0);
    w.reset();
    for(int i=0;i<50;++i) w.step({0,0});
    assert(centre()==31.5);
    for(int i=0;i<240;++i) w.step({0.4f,0});
    printf("Right: %.3f\n",centre());
    assert(centre()>39);
    for(int i=0;i<350;++i) w.step({-0.4f,0});
    printf("Left: %.3f\n",centre());
    assert(centre()<24);
    for(int i=0;i<420;++i) w.step({0,0.4f});
    assert(centre(true)>30);
    for(int i=0;i<450;++i) w.step({0,-0.4f});
    assert(centre(true)<17);
    for(int i=0;i<2400;++i) {
        if(i%20==0) w.ripple((i/20)%64,(i/20)%48);
        w.step({0.8f*sinf(i*.014f),0.7f*cosf(i*.009f)});
        centre();
    }
    for(int i=0;i<2000;++i) w.step({0,0});
    printf("Level: %.3f / %.3f\n",centre(),centre(true));
    assert(fabs(centre()-31.5)<0.15 && fabs(centre(true)-23.5)<0.15);
    puts("PASS: calibration, directions, conservation, stability, settling");
}
