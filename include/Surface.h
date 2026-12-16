#pragma once
#include "Studio.h"
#include "Water.h"

namespace lab {
// One off-screen buffer prevents flicker. On allocation failure draw directly.
struct Surface {
    M5Canvas frame{&M5.Display};
    bool buffered = false;
    void begin() {
        frame.setColorDepth(16);
        buffered = frame.createSprite(320,240) != nullptr;
        if (!buffered) Serial.println("Direct drawing (no sprite memory)");
    }
    static uint16_t colour(float height, float slope) {
        // Linear RGB565 stops from dark slate to luminous turquoise.
        static const int stops[][3]={{6,14,31},{10,37,68},{10,82,141},
            {0,145,190},{15,203,193},{127,239,216},{226,255,245}};
        float t=fminf(5.999f,fmaxf(0.f,height*2.3f+slope*2.8f));
        int i=(int)t;
        float a=t-i;
        int r=int(stops[i][0]*(1-a)+stops[i+1][0]*a);
        int g=int(stops[i][1]*(1-a)+stops[i+1][1]*a);
        int b=int(stops[i][2]*(1-a)+stops[i+1][2]*a);
        return uint16_t(((r>>3)<<11)|((g>>2)<<5)|(b>>3));
    }
    template<class Screen>
    void paint(Screen& screen,const Water& w,Pair force,const char* label) {
        for (int y=0;y<Water::H;++y) for (int x=0;x<Water::W;++x) {
            int k=y*Water::W+x;
            float slope=(x ? w.h[k-1]-w.h[k] : 0)+(y ? w.h[k-Water::W]-w.h[k] : 0);
            screen.fillRect(5*x,5*y,5,5,colour(w.h[k],slope));
        }
        screen.fillRoundRect(8,8,92,22,6,0x0044);
        screen.setTextSize(1);
        screen.setTextColor(0xFFFF);
        screen.setCursor(17,15);
        screen.print(label);
        screen.fillCircle(291,29,20,0x0044);
        screen.drawCircle(291,29,16,0x3CD5);
        screen.fillCircle(291+int(force.x*18),29+int(force.y*18),3,0xFDE8);
    }
    void draw(const Water& w,Pair force,const char* label) {
        if (buffered) {
            paint(frame,w,force,label);
            frame.pushSprite(0,0);
        } else paint(M5.Display,w,force,label);
    }
};
}
