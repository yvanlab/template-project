#ifndef networkUI_h
#define networkUI_h

#include "Arduino.h"

#include <baseHelper.h>
#include <configHelper.h>
#include <uiHelper.h>
#include <configuration.h>

class NetworkUI : public UiHelper
{
public:
    NetworkUI(uint8_t pinLed, Parameters *parameters, ConfigHelper *m_configuration) : UiHelper(pinLed, m_configuration) {m_parameters = parameters;};
    
    wl_status_t begin();



    virtual String  jsonParam();
    void jsonOptions();
    void displayParameters();        
    void setParameters();
    void saveParameters();

    void OTAOnStart();
    void clearEEPROM();

    protected:
    Parameters *m_parameters;
};

#endif
