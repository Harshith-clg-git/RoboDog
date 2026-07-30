#include <WiFi.h>
#include <WebSocketsClient.h>

const char* WIFI_SSID = "Neelima Bhupatiraju 2.4G";
const char* WIFI_PASSWORD = "8790762635";

const char* DG_API_KEY = "20a04dcd79fcb306f823c862ea3093ab7ed69dc6";

WebSocketsClient webSocket;

//------------------------------------------------------------

void webSocketEvent(WStype_t type, uint8_t *payload, size_t length)
{
    switch(type)
    {
        case WStype_DISCONNECTED:
            Serial.println("\n[WS] DISCONNECTED");
            break;

        case WStype_CONNECTED:
            Serial.println("\n[WS] CONNECTED TO DEEPGRAM");
            break;

        case WStype_TEXT:
            Serial.println("\n[WS] TEXT RECEIVED:");
            Serial.write(payload, length);
            Serial.println();
            break;

        case WStype_BIN:
            Serial.printf("\n[WS] BINARY (%u bytes)\n", length);
            break;

        case WStype_ERROR:
            Serial.println("\n[WS] ERROR");
            break;

        case WStype_PING:
            Serial.println("[WS] PING");
            break;

        case WStype_PONG:
            Serial.println("[WS] PONG");
            break;

        default:
            break;
    }
}

//------------------------------------------------------------

void setup()
{
    Serial.begin(115200);
    delay(1500);

    Serial.println();
    Serial.println("=================================");
    Serial.println("Deepgram Connection Test");
    Serial.println("=================================");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.print("Connecting WiFi");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(300);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi Connected");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());

    // Authorization header
    String headers = "Authorization: Token ";
    headers += DG_API_KEY;
    headers += "\r\n";

    webSocket.setExtraHeaders(headers.c_str());

    webSocket.onEvent(webSocketEvent);

    webSocket.setReconnectInterval(5000);

    Serial.println();
    Serial.println("Connecting to Deepgram...");

    webSocket.beginSSL(
        "api.deepgram.com",
        443,
        "/v1/listen?encoding=linear16&sample_rate=16000&channels=1"
    );
}

void loop()
{
    webSocket.loop();
}