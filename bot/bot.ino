#include <WiFi.h>
#include "led.h"
#include "motor.h"
#include "arm.h"

NetworkServer server(4444);

void bot(NetworkClient);

Led led0(2);
Motor motor1(32, 33);
Motor motor2(25, 26);
Motor motor3(14, 12);
Arm arm = Arm(25, 26);

String msg;

String velocidad1, velocidad2, velocidad3;
int v1, v2, v3;

String theta_1, theta_2;
int q_1, q_2;

const char* ssid = "rpinet";
const char* password = "rp1_N37!";

IPAddress ip(4,4,0,32);
IPAddress gateway(4,4,0,1);
IPAddress subnet(255,255,255,0);

void setup()
{
  WiFi.mode(WIFI_STA);
  WiFi.config(ip, gateway, subnet);
  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED) { led0.blink(1, 2000); }
  led0.blink(3, 200);

  // Serial.begin(115200);
  // Serial.println("");
  // Serial.println("WiFi connected!!");
  // Serial.print("IP Address: ");
  // Serial.println(WiFi.localIP());

  server.begin();
}

void loop()
{
  NetworkClient client = server.accept();

  if(client)
  {
    // Serial.println("New Client Connected");
    bot(client);
  }

  led0.blink(1, 500);
}

void bot(NetworkClient client)
{
  led0.blink(2, 300);

  while(client.connected())
  {
    if(client.available())
    {
      msg = client.readStringUntil('\n');

      if(msg == "q") break;

      velocidad1 = msg.substring(0,4);
      velocidad2 = msg.substring(4,8);
      velocidad3 = msg.substring(8,12);

      theta_1 = msg.substring(12, 15);
      theta_2 = msg.substring(15, 18);

      v1 = velocidad1.toInt();
      v2 = velocidad2.toInt();
      v3 = velocidad3.toInt();

      q_1 = theta_1.toInt();
      q_2 = theta_2.toInt();

      motor1.setVelocity(v1);
      motor2.setVelocity(v2);
      motor3.setVelocity(v3);

      arm.setPose(q_1, q_2);
    }
  }
  client.stop();
  // Serial.println("Client Disconnected");

  motor1.stop();
  motor2.stop();
  motor3.stop();
  arm.setPose(0, 0);

  led0.blink(2, 300);
}
