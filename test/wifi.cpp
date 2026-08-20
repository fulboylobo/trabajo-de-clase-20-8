#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "CESJT";
const char* password = "itisjtsmg";

const int ledPin[5] = {32, 33, 25, 26, 27}; 

const int anim1[3][5] = {
  {1, 0, 1, 0, 1},
  {0, 1, 0, 1, 0},
  {1, 1, 1, 1, 1}
};
const int anim2[2][5] = {
  {1, 0, 1, 0, 1},
  {0, 1, 0, 1, 0}
};

int animacion = 0;
WebServer server(80);

unsigned long tiempoAnterior = 0;
const long intervalo = 1000;
int pasoActual = 0;

const char pagina_template[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset='utf-8'>
  <title>Servidor Web ESP32,MUY CURIOSOS BEBE</title>
  <style>
  body { background-color: black; text-align: center; font-family: Arial, sans-serif; color: white; }
    .anim1 { width: 120px; height: 45px; background-color: blue; color: white; border: none; border-radius: 8px; font-size: 14px; font-weight: bold; cursor: pointer; margin: 10px; }
    .anim2 { width: 120px; height: 45px; background-color: yellow; color: black; border: none; border-radius: 8px; font-size: 14px; font-weight: bold; cursor: pointer; margin: 10px; }
    .off { width: 120px; height: 45px; background-color: red; color: white; border: none; border-radius: 8px; font-size: 14px; font-weight: bold; cursor: pointer; margin: 10px; }
    button:hover { opacity: 0.8; }
  </style>
</head>
<body>
  <h1 class='titulo'>CONTROL DE ANIMACIONES LED</h1>
  <p><a href='/toggleAnim1'><button class='anim1'>PRIMERA SECUENCIA</button></a></p>
  <p><a href='/toggleAnim2'><button class='anim2'>SEGUNDA SECUENCIA</button></a></p>
  <p><a href='/toggleApagar'><button class='off'>APAGAR</button></a></p>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  
  for(int i = 0; i < 5; i++) {
    pinMode(ledPin[i], OUTPUT);
    digitalWrite(ledPin[i], LOW);
  }

  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  int timeout = 20; 
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(5000);
    Serial.print(".");
    timeout--;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFallo la conexion. Reiniciando...");
    delay(5000);
    ESP.restart();
  }
  
  Serial.println("\nWiFi conectado!");
  Serial.print("Dirección IP: http://");
  Serial.println(WiFi.localIP());

  
  server.on("/", []() {

    server.send(200, "text/html", pagina_template);
  });

  server.on("/toggleAnim1", []() {
    animacion = 1;
    server.sendHeader("Location", "/");
    server.send(302, "text/plain", "");
  });

  server.on("/toggleAnim2", []() {
    animacion = 2;
    server.sendHeader("Location", "/");
    server.send(302, "text/plain", "");
  });

  server.on("/toggleApagar", []() {
    animacion = 0;
    
    server.sendHeader("Location", "/");
    server.send(302, "text/plain", "");
  });


  server.begin();
}

void loop() {
    
  server.handleClient();


  if (animacion == 1) {      
      for (int i = 0; i < 3; i++) {
        for(int j=0;j<5;j++){
            digitalWrite(ledPin[j], anim1[i][j]);
        }
        delay(500);
    }
}
  else if (animacion == 2) {
      for (int i = 0; i < 2; i++) {
        for(int j=0;j<5;j++){
            digitalWrite(ledPin[j], anim2[i][j]);
        }
        delay(500);
    }
  }
  else {
    for(int i = 0; i < 5; i++) {
    digitalWrite(ledPin[i], LOW);
    }
  }
}
