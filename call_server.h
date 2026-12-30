#pragma once
#include <Arduino.h>
#include <WebServer.h>
void callBegin(WebServer& server);                           
void callTick();                   
void callTicket(const char* name, bool admin, const char* device, char out[33]);  
void callClearHistory();                                       
void callForget(bool history);                               

const char* hubHelpRequest(const char* name, const char* device, const char* ip, const char* text, const char* epoch);
