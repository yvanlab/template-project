




#include <ArduinoJson.h>

#include "main.h"
#include "configuration.h"

#if defined(ARDUINO) && ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

Parameters::Parameters(unsigned char pinLed)
{
 
}

uint8_t Parameters::begin()
{
  return readData();
};





String Parameters::toJson()
{
  String ss;
/*
  uint8_t iIndex = 0;
      ss = toJsonLstBMP() + ",";

			ss = ss + toJsonParam();
			ss += ",";
      ss = ss + customPrg.toJson(); 
	
*/
  return ss;
}

String Parameters::toString()
{
  return "VER[";
}





uint8_t Parameters::readData()
{
  DEBUGLOG("");
  return 0;
}

uint8_t Parameters::writeData()
{
  DEBUGLOG("");
    return 0;
}
