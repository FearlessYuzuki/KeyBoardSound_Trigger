#include <iostream>
#include "KeyBoard_Detective_Module/ReadInput.h"

int main(){
    Detective d;
    MSG msg;
    d.Init();
    while (GetMessage(&msg,nullptr,0,0))
    {
        TranslateMessage(&msg);
		DispatchMessage(&msg);
    }
    
    return 0;
};