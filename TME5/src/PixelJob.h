#pragma once

#include "Screen.h"
#include "Scene.h"
#include "Pool.h"
namespace pr {

    class PixelJob {
        private:
            int x,y;
            const Scene& scene_;
            Screen screen_;
    public:
        PixelJob(int x,int y, const Scene& scene, Screen &screen_):x(x),y(y),scene_(scene),screen_(screen){

        }
        virtual void run() {
            screen_.setColor(x,y,screen_.computeColor(x,y));
        };
    };
}