#include <string>
#include <windows.h>
#include <algorithm>

bool startCommand(std::string command){
    
    std::string path = command;
    std::transform(command.begin(), command.end(), command.begin(), [](unsigned char c) { return std::tolower(c); });
    
    if(command == "cmd"){
        ShellExecuteA(
            NULL,
            "open",
            "cmd.exe",
            NULL,
            "C:\\Users\\alexm",
            SW_SHOWDEFAULT
        );
        return 1;
    }else if(command == "brave"){
        
        system(R"(start "" "C:\Program Files\BraveSoftware\Brave-Browser\Application\brave.exe")");
        return 1;
    
    }else if(command == "chrome"){
        
        system(R"(start "" "C:\Program Files\Google\Chrome\Application\chrome.exe")");
        return 1;
    
    }else if(command == "sublime"){
        
        system(R"(start "" "C:\Program Files\Sublime Text\sublime_text.exe")");
        return 1;
    
    }else if(command == "notepad"){
        
        system(R"(start "" "C:\Program Files\WindowsApps\Microsoft.WindowsNotepad_11.2609.11.0_x64__8wekyb3d8bbwe\Notepad\Notepad.exe")");
        return 1;
    
    }

    else{
        std::system(("explorer \"" + path + "\"").c_str());
        return 0;
    }
    
}