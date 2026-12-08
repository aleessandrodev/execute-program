#include <windows.h>

bool ctrl, r;

void updateInput(){
    
    ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    r = (GetAsyncKeyState('R') & 0x8000) != 0;
    
}