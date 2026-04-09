#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

// --- CONFIGURAÇÕES DE REDE ---
const char* ssid = "Unisep-Professores";
const char* password = "UnisepProf@#";

// --- CONFIGURAÇÕES DO HARDWARE ---
const int trigPin = D5; 
const int echoPin = D6; 

// Limites da lixeira
const int DISTANCIA_VAZIA = 21; 
const int DISTANCIA_CHEIA = 7;  

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  WiFi.begin(ssid, password);
  Serial.print("Conectando ao Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n[SISTEMA ONLINE]");
}

void loop() {
  // 1. LEITURA DO SENSOR
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracao = pulseIn(echoPin, HIGH, 30000);
  if (duracao == 0) {
    Serial.println("Erro: Sensor sem resposta!");
    delay(2000);
    return;
  }

  float distancia = (duracao * 0.0343) / 2;
  int porcentagem = map(distancia, DISTANCIA_VAZIA, DISTANCIA_CHEIA, 0, 100);

  // Clamping (Segurança)
  if (porcentagem > 100) porcentagem = 100;
  if (porcentagem < 0) porcentagem = 0;

  // 2. ENVIO PARA A API VIA GET (DINÂMICO)
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    // Montando a URL com os valores REAIS calculados
    // Formato: http://IP:PORTA/rota?codlixeira=1&porcentagem=VALOR
    String url = "http://172.18.0.154:8082/lixeiramovimento?codlixeira=3&porcentagem=" + String(porcentagem);
    
    Serial.print("Enviando para: ");
    Serial.println(url);

    http.begin(client, url); 
    int httpResponseCode = http.GET(); // Agora usamos GET para bater na sua API

    if (httpResponseCode > 0) {
      Serial.print("Sucesso! Resposta API: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Erro no envio HTTP: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  }

  delay(10000); 
}