#ifndef WEBSERVER_HANDLER_H
#define WEBSERVER_HANDLER_H

#include <Arduino.h>
#include <WebServer.h>

class WebServerHandler {
public:
    static void initServer();
    static void handleClient();
private:
    static void handleRoot();
    static void handleStream();
};

#endif
