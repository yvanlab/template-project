#ifndef BMP280Helper_h
#define BMP280Helper_h

#include "Arduino.h"

#include "baseHelper.h"
#include <Wire.h>
#include <SPI.h>


#include "mesureHelper.h"
#include <Adafruit_BMP280.h>

#define BPM_TEMPS_BEAU     1 //:   > 1020               :  Beau ou assez beau. Journées chaudes, nuits fraîches.
#define BPM_TEMPS_ORAGEUX  2 //: De 1013 à 1020 hPa	  :  Assez beau ou ondées orageuses. Journées chaudes, nuits un peu fraîches.
#define BPM_TEMPS_PLUIE    3 //: De 1006 à 1013 hPa   :	 Pluie ou averses avec un peu de vent. Temps doux.
#define BPM_TEMPS_TEMPETE  4 //:  < 1006 hPa	          :  Pluie et vent assez fort. Températures douces.

static const char string_0[] PROGMEM = "pas de prevision";   // "String 0" etc are strings to store - change to suit.
static const char string_1[] PROGMEM = "Beau ou assez beau"; //m_1.bmp
static const char string_2[] PROGMEM = "Assez beau ou ondees orageuses"; //m_2.bmp
static const char string_3[] PROGMEM = "Pluie ou averses avec un peu de vent"; //m_3.bmp
static const char string_4[] PROGMEM = "Pluie et vent assez fort";

static const char *weatherString[]  =  {string_0, string_1, string_2, string_3, string_4};

struct {
    MesureHelper m_temperature;
    MesureHelper m_pression;
} typedef BPM280Mesure;

class BMP280Helper : public Adafruit_BMP280
{
    BPM280Mesure bpm280Mesure;
    uint16_t m_maxNbMesures;
    
public:
    BMP280Helper() : Adafruit_BMP280()
    {
        bpm280Mesure.m_temperature.clear();
        bpm280Mesure.m_pression.clear();
    };

    void Begin (uint16_t maxNbMesures) {
        //bool status = begin(BMP280_ADDRESS_ALT);
        // SDA 21
        // SCL 22
        //sda
        m_maxNbMesures = maxNbMesures;
        
        bool status = begin(BMP280_ADDRESS_ALT);
        
        if (!status) {
            Serial.println(F("Could not find a valid BMP280 sensor, check wiring or "
                      "try a different address!"));
            Serial.print("SensorID was: 0x"); Serial.println(sensorID(),16);
            DEBUGLOG("Could not initiate BMP280");
            return;
        }

        /* Default settings from datasheet. */
        setSampling(Adafruit_BMP280::MODE_NORMAL,     /* Operating Mode. */
                  Adafruit_BMP280::SAMPLING_X2,     /* Temp. oversampling */
                  Adafruit_BMP280::SAMPLING_X16,    /* Pressure oversampling */
                  Adafruit_BMP280::FILTER_X16,      /* Filtering. */
                  Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */
    }

    void addBMPSample()
    {
        bpm280Mesure.m_temperature.addSample((float)readTemperature());
        bpm280Mesure.m_pression.addSample(readPressure());
    };

    BPM280Mesure &readBPM280()
    {
        if (bpm280Mesure.m_temperature.m_nbreMeasure < m_maxNbMesures)
        {
            bpm280Mesure.m_temperature.addSample((float)readTemperature());
        } else {
           bpm280Mesure.m_temperature.readMesure();
        }   
        
        if (bpm280Mesure.m_pression.m_nbreMeasure < m_maxNbMesures)
        {
            bpm280Mesure.m_pression.addSample(readPressure());
        } else {
            bpm280Mesure.m_pression.readMesure();
        }

        return bpm280Mesure;
    };

    BPM280Mesure &getLastBPM280() {
        return bpm280Mesure;
    }


    void clear() {
        bpm280Mesure.m_pression.clear();
        bpm280Mesure.m_temperature.clear();

    }

    uint8_t getWeatherTrend() {
        float fPression = bpm280Mesure.m_pression.getCurrentValue();
        if  (fPression>102000) return BPM_TEMPS_BEAU;
        if  (fPression>101300 && fPression<102000) return BPM_TEMPS_ORAGEUX;
        if  (fPression>100600 && fPression<101300) return BPM_TEMPS_PLUIE;
        if  (fPression<100600 ) return BPM_TEMPS_TEMPETE;
        return BPM_TEMPS_BEAU;
      }

      String getWeatherString() {
        uint8_t iTrend =  getWeatherTrend();
        return  weatherString[iTrend];
      }



};
#endif
