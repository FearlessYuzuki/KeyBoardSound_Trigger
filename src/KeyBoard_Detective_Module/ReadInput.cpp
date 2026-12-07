#include "KeyBoard_Detective_Module/ReadInput.h"


void Detctive::Init(){
    RAWINPUTDEVICE RD_DEVICES[1];

    g_pBuffer = malloc(g_bufferSize);

    RD_DEVICES[0].usUsagePage = 0x01;
    RD_DEVICES[0].usUsage     = 0x06;
    RD_DEVICES[0].dwFlags     = RIDEV_NOLEGACY;
    RD_DEVICES[0].hwndTarget  = 0;

    if(RegisterRawInputDevices(RD_DEVICES, 1, sizeof(RD_DEVICES[0])) == FALSE){
        std::cout<<"[Error!]: "<<GetLastError()<<std::endl;
        free(g_pBuffer);
        g_pBuffer = nullptr;
        //print Error Messages because Register Faild;
    }
}

void Detctive::ProcessInput(const RAWINPUT* input){
   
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