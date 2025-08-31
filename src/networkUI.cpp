
#include "main.h"
#include "UiHelper.h"
#include "networkUI.h"
#include "Arduino.h"



wl_status_t NetworkUI::begin() {
	wl_status_t res = UiHelper::begin();

	//_server->on("/status", std::bind(&NetworkUI::dataJson, this));
	_server->on("/param", std::bind(&NetworkUI::displayParameters, this));
	_server->on("/setParam", std::bind(&NetworkUI::setParameters, this));
	_server->on("/jsonParam", std::bind(&NetworkUI::jsonParam, this));
	_server->on("/jsonOptions", std::bind(&NetworkUI::jsonOptions, this));

	_server->on("/saveParam", std::bind(&NetworkUI::saveParameters, this));

	/*
	_server->on("/config", std::bind(&NetworkUI::configPage, this));
	_server->on("/prog", std::bind(&NetworkUI::progPage, this));
	*/
		return res;
}

void  NetworkUI::jsonOptions() {
	String ss;
	callback(FUNCTION_IN);
	digitalWrite(PIN_LED, LOW);
	//mpPages->stopTimer();
	DEBUGLOG("Options");


	//loadFromSpiffs("/options.json");
 	File dataFile = SPIFFS.open("/options.json", "r");
	if (!dataFile)
    {
        Serial.println("Failed to open file /options.json");
    }
	ss = dataFile.readString();
	dataFile.close();
	//DEBUGLOGF("options.json : %s\n",ss.c_str());
Serial.println(ESP.getFreeHeap() );
Serial.printf("\nFree Stack Space: %d\n", uxTaskGetStackHighWaterMark(NULL));

	
Serial.printf("\nFree Stack Space: %d\n", uxTaskGetStackHighWaterMark(NULL));
Serial.println(ESP.getFreeHeap() );
Serial.println(ESP.getFreePsram());
 	_server->send(200, "text/html", ss);
	//mpPages->startTimer();
	digitalWrite(PIN_LED, HIGH);
	callback(FUNCTION_OUT);
}


String  NetworkUI::jsonParam() {
	
	DEBUGLOG("jsonParam");
	callback(FUNCTION_IN);
	//mpPages->stopTimer();
	String tt("{\"module\":{");
	tt += m_configuration->toJson() + "},"; 
	tt += "\"setting\":{" + m_parameters->toJson() + "}";
	tt += "}";	
	_server->send(200, "text/html", tt);
	callback(FUNCTION_OUT);

	return tt;
}


#ifdef OTA_FOR_ATOM
void NetworkUI::OTAOnStart()
{
	digitalWrite(PIN_LED, LOW);
	mpPages->stopTimer();
	DEBUGLOG("My OTA");
	wfManager->OTAOnStart();
	digitalWrite(PIN_LED, HIGH);
}
#endif

void NetworkUI::saveParameters()
{
	callback(FUNCTION_IN);
	
	m_parameters->writeData();

	callback(FUNCTION_OUT);
}



void NetworkUI::setParameters()
{
	bool changed = false;
	//String str;

	DEBUGLOG("SetData");
#ifdef MCPOC_TEST
	for (uint8_t i = 0; i < _server->args(); i++)
	{
		DEBUGLOGF("[%s,%s]\n", _server->argName(i).c_str(), _server->arg(i).c_str());
	}
	DEBUGLOG("");
#endif

	String str;
	if ((str = _server->arg("freq")) != NULL)
	{
	
	}
	else if ((str = _server->arg("def")) != NULL)
	{
	
	}
	else if (_server->hasArg("prgHour") || _server->hasArg("prgPage") || _server->hasArg("prgDuration") )
	{
	
	}
	else if (_server->hasArg("page"))
	{
	
	}
	
	//phPresence->forceStatus(true);
	_server->send(200, "text/html", "ok");
	//dataPage();
}

void NetworkUI::displayParameters()
{
	DEBUGLOG("dataPage");
	callback(FUNCTION_IN);
	digitalWrite(PIN_LED, LOW);

	loadFromSpiffs("/index.html");

	//phPresence->forceStatus(true);
	digitalWrite(PIN_LED, HIGH);
	callback(FUNCTION_OUT);
}

