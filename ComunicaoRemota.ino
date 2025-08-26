#include <WiFi.h>
#include <Protese.h>

Protese protese;
const char* ssid = "PontoAP"; // nome da rede WiFi Direct
const char* password = "123456789"; // senha da rede (opcional)
WiFiClient client;
IPAddress serverIP(192, 168, 4, 1); // IP do servidor
int value1, value2, value3;

void setup() {
  WiFi.mode(WIFI_STA); // modo Station (cliente)
  WiFi.begin(ssid, password); // se conecta à rede WiFi Direct
  while (WiFi.status() != WL_CONNECTED) {
    delay(10);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi.");
  // put your setup code here, to run once:

  Serial.begin(115200);

  bool* ig = protese.getIgnorados();
  ig[0] = true;
  ig[1] = true;
  ig[2] = true;
  ig[3] = true;
  ig[4] = true;

  protese.setMaxSetpoint(Protese::TODOS, 800);

  PID dedos = protese.getPID(Protese::TODOS);
  dedos.SetOutputLimits(-255, 255);
  dedos.SetTunings(0.001, 0.0001, 0.0005);
  dedos.SetSampleTime(10);
}

void loop() {
  // put your main code here, to run repeatedly:
 if (!client.connected()) { // se não estiver conectado ao servidor
    Serial.println("Connecting to Server...");
    client.connect(serverIP, 80); // conecta ao servidor
  } else { // se estiver conectado
    client.read((uint8_t*)&value1, sizeof(int)); // recebe dados do servidor
//    client.read((uint8_t*)&value2, sizeof(int));
//    client.read((uint8_t*)&value3, sizeof(int));
    Serial.println(value1);
//    Serial.print(",");
//    Serial.print(value2);
//     Serial.print(",");
//    Serial.println(value3);
   if(value1 >=400)
   { 
     protese.estado(Protese::TODOS,false);
     delay(5000);  // fechar
    //delay(30); 
   // client.disconnect(serverIP, 80);
  }
  else
  {
    protese.estado(Protese::TODOS,true);// Abrir
    delay(5000);  
  }
    delay(30); // tempo para receber novos dados do servidor
          
  }
}
