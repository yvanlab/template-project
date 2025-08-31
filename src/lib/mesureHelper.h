#ifndef MesureHelper_h
#define MesureHelper_h

#include "Arduino.h"

#include "baseHelper.h"

class MesureHelper
{
public:
    MesureHelper() {}

    void addSample(float value)
    {
        m_cumulValue += value;
        m_nbreMeasure++;
     
    }

    void clear()
    {
        m_cumulValue = 0;
        m_nbreMeasure = 0;
        m_minValue = 100000.0;
        m_maxValue = -100000.0;
        m_previousValue = 0;
    }

    double readMesure()
    {
        double value  = m_cumulValue / m_nbreMeasure;
        if (value < m_minValue)
            m_minValue = value;
        if (value > m_maxValue)
            m_maxValue = value;
        m_previousValue = m_currentValue;
        m_currentValue = value;
        m_cumulValue =0;
        m_nbreMeasure=0;
        return value;
    }
    double getMaxMesure()
    {
        return m_maxValue;
    }

    double getMinMesure()
    {
        return m_minValue;
    }

    double getPreviousValue() {
        return m_previousValue;
    }

    double getCurrentValue() {
        return m_currentValue;
    }


    
public:
    double m_minValue = +100000.0;
    double m_maxValue = -1 * 100000.0;
    double m_previousValue = 0.0;
    double m_currentValue = 0.0;

    double m_cumulValue = 0;
    uint16_t m_nbreMeasure = 0;
};
#endif
