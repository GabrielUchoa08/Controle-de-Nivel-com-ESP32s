#ifndef CONFIG_H
#define CONFIG_H

// WiFi
const char* ssid = "Rescossia";
const char* password = "gami0616";

// Sensor
const int PIN_SENSOR = 34;

// Semáforo
const int LED_VERDE = 25;
const int LED_BOMBA = 26;      // amarelo
const int LED_VERMELHO = 27;

// Calibração do sensor
const int SENSOR_SECO = 800;
const int SENSOR_CHEIO = 1800;

// Controle
const int NIVEL_MINIMO = 40;
const int NIVEL_MAXIMO = 80;

#endif