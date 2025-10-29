#define BLYNK_TEMPLATE_ID "ID DE BLYNK"
#define BLYNK_TEMPLATE_NAME "IOT 29"
#define BLYNK_AUTH_TOKEN "TOKEN DE AUTENTICACIÓN DE BLYNK"


#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "NOMBRE DE LA RED WIFI";
char pass[] = "CONTRASEÑA DE LA RED WIFI";

const int pirPin = 13;
const int ledFisico = 19;
const int buzzerPin = 21;

bool alarmaActiva = true;

BlynkTimer timer;

BLYNK_WRITE(V1) {
  alarmaActiva = param.asInt();
}

void verificarMovimiento() {
  int estadoPIR = digitalRead(pirPin);

if(alarmaActiva){
  digitalWrite(ledFisico, estadoPIR);
  digitalWrite(buzzerPin, estadoPIR);

  Blynk.virtualWrite(V0, estadoPIR);
} else{
  digitalWrite(ledFisico, LOW);
  digitalWrite(buzzerPin, LOW); 
}
  

}

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledFisico, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(500L, verificarMovimiento);
}

void loop() {
  Blynk.run();
  timer.run();
}
