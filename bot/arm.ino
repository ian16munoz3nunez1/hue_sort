#include <WiFi.h>
#include "arm.h"

#define led 2

WiFiServer server(4444);

const char* ssid = "IZZI-BC36";
const char* password = "vm5sstg3";

IPAddress ip(192,168,1,32);
IPAddress gateway(192,168,1,1);
IPAddress mask(255,255,255,0);

String msg;
String theta_1, theta_2;
int q_1, q_2;
Arm arm = Arm(25, 26);

void blink(int n, int t)
{
  for(int i = 0; i < n; i++)
  {
    digitalWrite(led, HIGH);
    delay(t);
    digitalWrite(led, LOW);
    delay(t);
  }
}

void setup()
{
  pinMode(led, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.config(ip, gateway, mask);
  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED) {}

  blink(3, 100);

  server.begin();
}

void loop()
{
  WiFiClient client = server.accept();

  if(client)
  {
    blink(2, 300);

    while(client.connected())
    {
      if(client.available())
      {
        msg = client.readStringUntil('\n');

        if(msg == "q") break;

        theta_1 = msg.substring(0, 3);
        theta_2 = msg.substring(3, 6);

        q_1 = theta_1.toInt();
        q_2 = theta_2.toInt();

        arm.setPose(q_1, q_2);
      }
    }

    client.stop();
    blink(2, 300);
  }
}
