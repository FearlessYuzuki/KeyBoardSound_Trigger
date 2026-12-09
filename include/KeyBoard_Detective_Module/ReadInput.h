#pragma once

#include <iostream>
#include <string>
#include <windows.h>
#include <stdio.h>
#include <vector>

class Detective{
private:
    UINT  g_bufferSize = 64 * sizeof(RAWINPUT);
    void* g_pBuffer    = NULL;
    WNDCLASSA g_EmptyWnd = {};

public:
    Detective(){
       // build the class type
    }

public:
    //Test Input Detective

    //NOTICE: 8K KeyBoard Does Not Have More input than 1K Keyboard
    //But Mouse will
    void Process_And_P_Input(const RAWINPUT* input);

    void Init();//init all window Register Devices etc

    static LRESULT CALLBACK g_Wndproc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lparam);
    
public:
    virtual ~Detective(){
        free(g_pBuffer);
    };
};