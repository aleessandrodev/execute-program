#include "raylib.h"
#include "input.h"
#include "listCommand.h"
#include "shadow.h"
#include "clipboard.h"
#include <string>
#include <vector>


struct areaDimension{

    int width;
    int height;
    
};


int main()
{
    SetConfigFlags(FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TOPMOST);
    InitWindow(700, 700, "CR");
    SetTargetFPS(0);
    
    SetExitKey(KEY_NULL);
    
    bool hide = true;

    SetWindowSize(GetMonitorWidth(0)-1, GetMonitorHeight(0)-1);
    SetWindowPosition(0 ,0);
    
    areaDimension areaSize;
    
    areaSize.width = 350;
    areaSize.height = areaSize.width * 1/6;
    
    Rectangle area{
        
        (float)GetScreenWidth()/2 - areaSize.width/2,
        (float)GetScreenHeight()/2 - areaSize.height/2,
        (float)areaSize.width,
        (float)areaSize.height
        
    };
    
    int BorderSize = 10;
    
    Rectangle areaBorder{
        
        (float)GetScreenWidth()/2 - (areaSize.width + BorderSize )/2 ,
        (float)GetScreenHeight()/2 - (areaSize.height + BorderSize )/2,
        (float)areaSize.width + BorderSize ,
        (float)areaSize.height + BorderSize 
        
    };
    
    
    int c;
    std::string wordKey; 
    
    int FontSize = 30;
    Font font;
    font = LoadFontEx("Roboto.ttf", FontSize, nullptr, 0);
    
    std::vector<std::string>chronology;
    int cIndex = 0;
    
    
    while(!WindowShouldClose()){
        
        updateInput();
        
        
        if((IsKeyPressed(KEY_ESCAPE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))&& hide == true){
            SetWindowState(FLAG_WINDOW_HIDDEN);
            hide = false;
        }
        
        
        
        if(ctrl && r && hide == false){
            ClearWindowState(FLAG_WINDOW_HIDDEN);
            wordKey = "";
            hide = true;
        }
        
        if(ctrl && IsKeyPressed(KEY_V)){
            wordKey += readClipboard();
        }
        
        c = GetCharPressed();
        while (c > 0) {
            if (c >= 32 && c <= 125) wordKey += (char)c;
            c = GetCharPressed();
        }
        
        if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !wordKey.empty()) {
            wordKey.pop_back();
        }
        
        if(IsKeyPressed(KEY_DOWN)){
            if(cIndex > 0){
                cIndex--;
                wordKey = chronology[cIndex];
            }
            
        }else if(IsKeyPressed(KEY_UP)){
            if((size_t)cIndex+1 < chronology.size()){
                cIndex++;
                wordKey = chronology[cIndex];
            }else{
                cIndex = chronology.size();
                wordKey = "";

            }
            
        }
        
        if(IsKeyPressed(KEY_ENTER)){
            
            startCommand(wordKey);
            chronology.push_back(wordKey);
            cIndex = chronology.size();
            
            SetWindowState(FLAG_WINDOW_HIDDEN);
            hide = false;

        }
        
        
        int sizeText = MeasureText(wordKey.c_str(), FontSize);
        
        if(sizeText >= areaSize.width-10){
        
            area.width = MeasureText(wordKey.c_str(), FontSize)/* areaSize.width*/ ; 
            areaBorder.width = MeasureText(wordKey.c_str(), FontSize)/* areaSize.width*/;
            
            
            area.x = GetScreenWidth()/2 - area.width/2;
            areaBorder.x = GetScreenWidth()/2 - (areaBorder.width + BorderSize)/2;
            
        }else{
            area.width = areaSize.width;
            areaBorder.width = areaSize.width + BorderSize;
            
            area.x = GetScreenWidth()/2 - areaSize.width/2;
            areaBorder.x = GetScreenWidth()/2 - (areaSize.width + BorderSize)/2;
        }
        
        
        BeginDrawing();
            ClearBackground(BLANK);
            
            drawShadowBox(areaBorder, 6, 15, 180);
            
            DrawRectangleRounded(areaBorder, 3, 128, Color(32, 32, 32, 255));
            DrawRectangleRounded(area, 3, 128, Color(36, 36, 36, 255));
            
            Vector2 fontDimension = MeasureTextEx(font, wordKey.c_str(), FontSize, 1);
            
            DrawTextEx(font, wordKey.c_str(), {area.x + area.width/2 - fontDimension.x/2, area.y + area.height/2 - fontDimension.y/2}, FontSize, 1, WHITE);
            
            
        EndDrawing();

    }
    
	CloseWindow();
    
	return 0;
}
