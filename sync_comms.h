#ifndef SYNC_COMMS_H
#define SYNC_COMMS_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/queue.h>

typedef struct {
    float tilt_angle;
    float soil_moisture;
} SensorData;

// Menambahkan kemiringan dan kelembapan
typedef struct {
    float fos_value;
    char status[20];
    float tilt_angle;     
    float soil_moisture;  
} ProcessedData;

extern SemaphoreHandle_t Mutex_I2C;
extern SemaphoreHandle_t Sem_Alert;
extern QueueHandle_t Queue_Sensor;
extern QueueHandle_t Queue_IoT;

void init_SyncComms();
void Task_IoT(void *pvParameters);

#endif