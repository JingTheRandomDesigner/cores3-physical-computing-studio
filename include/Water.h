#pragma once
#include "Tilt.h"

namespace lab {
// Top view. h is depth. u and v are velocities across right and lower faces.
// Units are grid cells and fixed simulation steps, not measured SI quantities.
struct Water {
    static constexpr int W=64, H=48, N=W*H;
    float h[N], u[N], v[N], delta[N];

    void reset() {
        for (int i=0; i<N; ++i) { h[i]=1; u[i]=v[i]=0; }
    }
    // A pulse redistributes water from a ring of neighbours to the centre.
    void ripple(int x,int y) {
        if (x<2 || y<2 || x>=W-2 || y>=H-2) return;
        int k=y*W+x;
        for (int j=-2; j<=2; ++j) for (int i=-2; i<=2; ++i) {
            if (i*i+j*j<3 || i*i+j*j>5) continue;
            int t=k+j*W+i;
            float volume=h[t]*0.19f;
            h[t]-=volume;
            h[k]+=volume;
        }
    }
    // Pressure differences level the surface. Tilt drives flow downhill.
    // Upwind transport moves at most 20% through any face in one step.
    void edge(int a,int b,float& speed,float force) {
        float velocity=retention*speed+0.105f*(h[a]-h[b])+strength*force;
        speed=fmaxf(-0.2f,fminf(0.2f,velocity));
        float flux=speed*(speed>0 ? h[a] : h[b]);
        delta[a]-=flux;
        delta[b]+=flux;
    }
    void step(Pair force) {
        for (int k=0;k<N;++k) delta[k]=0;
        for (int y=0;y<H;++y) for (int x=0;x<W;++x) {
            int k=y*W+x;
            if (x+1<W) edge(k,k+1,u[k],force.x);
            if (y+1<H) edge(k,k+W,v[k],force.y);
        }
        // No edges to the exterior, so no mass escapes.
        for (int k=0;k<N;++k) h[k]+=delta[k];
    }
};
}
