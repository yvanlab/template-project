#include <main.h>

/*
GPIO23	Status LED
GPIO32	Relay #1
GPIO33	Relay #2
GPIO25	Relay #3
GPIO26	Relay #4
*/

#include <WiFi.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <esp_wifi.h>
#include <SPIFFS.h>
#include <Update.h>
#include <arduino.h>

#include "main.h"

using namespace MyDebug;

portMUX_TYPE wtimerMux = portMUX_INITIALIZER_UNLOCKED;
TaskHandle_t Task1;
TaskHandle_t Task2;

uint8_t pinLed = 5;
ConfigHelper config(pinLed);
Parameters param(pinLed);
WifiHelper myWifi(pinLed, &config);
NetworkUI ui(pinLed, &param, &config);


void setup()
{
	Serial.begin(115200); // delay(500);
	Serial.println("start debuging");

	Serial.printf("Arduino Stack was set to %d bytes\n", getArduinoLoopTaskStackSize());
	Serial.printf("\nSetup() - Free Stack Space: %d\n", uxTaskGetStackHighWaterMark(NULL));
		
	DEBUGLOGF("Frq : %d \n", ESP.getCpuFreqMHz());
	DEBUGLOGF("Temp : %f \n", temperatureRead());
	disableCore0WDT();
	disableCore1WDT();

	config.begin();
	param.begin();
	myWifi.begin();
	MyDebug::begin(DEBUG_SERIAL | DEBUG_TELNET, config.m_moduleName.c_str());
	DEBUGLOG(myWifi.toString());
	
	ui.begin();
	


	mtTimer.begin(timerFrequence);
	mtTimer.setCustomMS(50);

}

void loop()
{
	ui.handleServer();
	MyDebug::handle();
	//   if (mtTimer.isCustomPeriod())
	// 		{
	// 				mpPages->displayPage();
	// 		}
	
	if (mtTimer.is25MSPeriod()){
		//mq135_sensor.addPPMSample();
	}
	if (mtTimer.is1MNPeriod()){
		DEBUGLOG("ping");
;
	}



#ifdef MCPOC_TEST
	if (Serial.available())
	{
		char c = Serial.read();
		Serial.print(c);
		if (c == 'm')
		{
			Serial.println(String(ESP.getFreeHeap() / 1000));
		}
		else if (c == 'n')
		{
;
		}
		else if (c == 's')
		{
;
		}
		else if (c == 'S')
		{
;
		}
		else if (c == 'D')
		{
;
		}
		else if (c == 'r')
		{
;		}
		else if (c == 't')
		{
;
		}		
		else if (c == 'd')
		{
;
		}

	}
#endif

	mtTimer.clearPeriod();
}
