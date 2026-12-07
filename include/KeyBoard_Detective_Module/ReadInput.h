#pragma once

#include <iostream>
#include <string>
#include <windows.h>
#include <stdio.h>
#include <vector>

class Detctive{
private:
    UINT  g_bufferSize = 64 * sizeof(RAWINPUT);
    void* g_pBuffer    = NULL;

public:
    Detctive(){
       // build the class type
    }

public:
    //Test Input Detective

    //NOTICE: 8K KeyBoard Does Not Have More input than 1K Keyboard
    //But Mouse Could
    void ProcessInput(const RAWINPUT* input);

    void Init();

public:
    virtual ~Detctive(){
        free(g_pBuffer);
    };
};