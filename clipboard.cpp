#include <windows.h>
#include <string>

std::string readClipboard(){
        
    std::string result;

    if (!OpenClipboard(nullptr)) return result;

    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    if (h != nullptr)
    {
        wchar_t* p = static_cast<wchar_t*>(GlobalLock(h));
        if (p != nullptr)
        {
            int size = WideCharToMultiByte(CP_UTF8, 0, p, -1,nullptr, 0, nullptr, nullptr);
            if (size > 1)
            {
                result.resize(size - 1);
                WideCharToMultiByte(CP_UTF8, 0, p, -1,&result[0], size, nullptr, nullptr);
            }
            GlobalUnlock(h);
        }
    }

    CloseClipboard();
    return result;
    
}