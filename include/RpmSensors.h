#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include "Config.h"

// Número de amostras mantidas pelo filtro de moda por sensor
#define RPM_MODE_HISTORY_SIZE 3

// Estrutura para armazenar os dados de cada sensor
struct SensorState
{
    volatile unsigned long periodInMicros;
    volatile unsigned long lastInterruptTime;
    float rpm;

    // Buffer circular para o filtro de moda (usado apenas se habilitado por sensor)
    float    rpmHistory[RPM_MODE_HISTORY_SIZE];
    uint8_t  rpmHistoryIdx;   // próxima posição de escrita no buffer
    uint8_t  rpmHistoryCount; // quantas amostras válidas já foram registradas
};

class RpmSensors
{
public:
    void begin();
    void update(); // Calcula os RPMs
    void getRpmsJson(JsonDocument &doc);

private:
    static void IRAM_ATTR isr0();
    static void IRAM_ATTR isr1();
    static void IRAM_ATTR isr2();
    static void IRAM_ATTR isr3();

    static void IRAM_ATTR handleInterrupt(int sensorIndex);

    static SensorState sensorStates[4];
    static const uint8_t sensorPins[4];
    unsigned long lastCalculationTime;
};
