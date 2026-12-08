#include "raylib.h"
#include <cmath>
#include <algorithm>


void drawShadowBox(Rectangle rec, int definition, int size, float alpha){
    
    for(int i = 0; i < size; i+= definition){
        DrawRectangleRounded(
        {
            rec.x - i/2,
            rec.y - i/2,
            rec.width + i,
            rec.height + i
            
        },
        3,
        128,
        Color(255,255,255, std::clamp((alpha-(float)i/(float)size * alpha), 0.0f, 255.0f))
        
        
        );
    }
    
}