#pragma once

#include <vector>
#include <map>

#include <Arduino.h>
#include <ESP8266WiFi.h>

struct Request
{
    String requestLine;
    std::vector<String> headerStrArr;
    String bodyStr;

    enum class Method
    {
        GET,
        POST
    };

    Method method;
    String path;
    String httpVersion;

    std::map<String, String> headers;

    Request(WiFiClient client);

    void rawParse(String rawRequest);

    void formatParse();
};
