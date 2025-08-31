#ifndef MQ135Helper_h
#define MQ135Helper_h

#include "Arduino.h"

#include "baseHelper.h"

#include "MQ135.h"
#include "mesureHelper.h"

#define AVERAGE_HUMIDITY 25

class MQ135Helper : public MQ135, MesureHelper
{
public:
    MQ135Helper(uint8_t pin) : MQ135(pin)
    {
        clear();
    };

    void Begin(uint16_t maxNbMesures) {
        m_maxNbMesures = maxNbMesures;

    }

    void addPPMSample(float temperature, float humidity)
    {
        addSample(getCorrectedPPM(temperature, humidity));
    };

    uint16_t readPPM()
    {
        if (m_nbreMeasure < m_maxNbMesures)
        {
            addSample((double)getPPM());
        } else {
            m_currentPPM  = (uint16_t)readMesure();
            clear();
        }
        return m_currentPPM;
    };

    uint16_t getCurrentPPM() {
        return (uint16_t) m_currentPPM;
    }
    
protected:
    uint16_t m_currentPPM;
    uint16_t m_maxNbMesures;

};
#endif
