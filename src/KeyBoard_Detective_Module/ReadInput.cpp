#include "KeyBoard_Detective_Module/ReadInput.h"


void Detective::Init(){
//=============================================================//
    /*Use: Register Windows To Recive Msg*/

    g_EmptyWnd.lpfnWndProc = Detective::g_Wndproc;
    g_EmptyWnd.hInstance =  GetModuleHandle(nullptr);
    g_EmptyWnd.lpszClassName = "Window_Listener";

    RegisterClassA(&g_EmptyWnd);
    HWND hWnd = CreateWindowExA(
            0,
            g_EmptyWnd.lpszClassName, 
            "",
            0,
            0, 0, 0, 0,
            HWND_MESSAGE,            
            nullptr,
            g_EmptyWnd.hInstance,     
            nullptr
    );        
    SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));  
                                                                   
//===============================================================//

//===============================================================//

    /*Use: Register Devieces*/

    RAWINPUTDEVICE RD_DEVICES[1];

    g_pBuffer = malloc(g_bufferSize); //Need Free

    RD_DEVICES[0].usUsagePage = 0x01;
    RD_DEVICES[0].usUsage     = 0x06;
    RD_DEVICES[0].dwFlags     = RIDEV_INPUTSINK;
    RD_DEVICES[0].hwndTarget  = hWnd;

    if(RegisterRawInputDevices(RD_DEVICES, 1, sizeof(RD_DEVICES[0])) == FALSE){
        std::cout<<"[Error!]: "<<GetLastError()<<std::endl;
        //print Error Messages because Register Faild;
        free(g_pBuffer); //Free While is not Register Sucessus(typo)
        g_pBuffer = nullptr;
    }


}

LRESULT Detective::g_Wndproc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    Detective* self = reinterpret_cast<Detective*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    switch (msg)
    {
        case WM_INPUT:
            if(self!=nullptr){
                UINT size = self->g_bufferSize;
                UINT bytesRead = GetRawInputData((HRAWINPUT)lParam, RID_INPUT, self->g_pBuffer, &size, sizeof(RAWINPUTHEADER));
                if (bytesRead != (UINT)-1) {
                    const RAWINPUT* input = reinterpret_cast<const RAWINPUT*>(self->g_pBuffer);
                    self->Process_And_P_Input(input);
                }
            }
            return DefWindowProc(hwnd, msg, wParam, lParam);
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }

}


void Detective::Process_And_P_Input(const RAWINPUT* input){
   
    if (input->header.dwType == RIM_TYPEKEYBOARD)
    {
        const RAWKEYBOARD* kb = &input->data.keyboard;
        const char* transition = (kb->Flags & RI_KEY_BREAK) ? "up" : "down";
        const char* extended   = (kb->Flags & RI_KEY_E0)    ? " e0" :
                                 (kb->Flags & RI_KEY_E1)    ? " e1" : "";
        printf("keyboard: vk=0x%02x scan=0x%02x %s%s msg=0x%04x extra=0x%08x\n",
            kb->VKey, kb->MakeCode, transition, extended,
            kb->Message, kb->ExtraInformation);
    }

}

