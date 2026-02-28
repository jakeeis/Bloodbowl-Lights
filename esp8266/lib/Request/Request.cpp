#include "Request.hpp"

Request::Request(WiFiClient client)
{
    String rawRequest = "";

    unsigned long currentTime = millis();
    unsigned long previousTime = currentTime;
    const long timeoutTime = 100;

    while (client.connected() && currentTime - previousTime <= timeoutTime)
    {
        currentTime = millis();
        if (client.available())
            rawRequest += (char)client.read();
    }

    rawParse(rawRequest);
    formatParse();
}

void Request::rawParse(String rawRequest)
{
    enum ParseStage
    {
        REQUEST_LINE,
        HEADERS,
        BODY
    };

    enum ParseStage parseStage = REQUEST_LINE;

    int currHeader = 0;
    for (int i = 0; i < rawRequest.length(); i++)
    {
        char c = rawRequest[i];

        switch (parseStage)
        {
        case REQUEST_LINE:
            if (c == '\n')
                parseStage = HEADERS;
            else if (c != '\r')
                requestLine += c;
            break;
        case HEADERS:
            if (c == '\n')
                currHeader++;
            else if (c != '\r')
            {
                if (headerStrArr.size() == currHeader)
                    headerStrArr.push_back("");

                headerStrArr[currHeader] += c;
            }
            else
            {
                if (headerStrArr.size() == currHeader)
                {
                    i++;
                    parseStage = BODY;
                }
            }
            break;
        case BODY:
            bodyStr += c;
            break;
        }
    }
}

void Request::formatParse()
{
    for (auto header : headerStrArr)
    {
        String key = "";
        String value = "";
        bool isValue = false;

        for (int i = 0; i < header.length(); i++)
        {
            char c = header[i];

            if (!isValue && c == ':')
            {
                isValue = true;
                i++;
                continue;
            }

            if (isValue)
                value += c;
            else
                key += c;
        }

        headers[key] = value;
    }

    int stage = 0;
    String requestLineVals[] = {"", "", ""};
    for (char c : requestLine)
    {
        if (c == ' ')
            stage++;
        else
            requestLineVals[stage] += c;
    }

    if (requestLineVals[0] == "GET")
        method = Method::GET;
    else if (requestLineVals[0] == "POST")
        method = Method::POST;

    path = requestLineVals[1];
    httpVersion = requestLineVals[2];
}
