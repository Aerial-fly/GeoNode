#include "sensor_task.h"
#include "sync_comms.h" 
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <DHT.h>

#define DHTPIN 15 
#define DHTTYPE DHT22 

Adafruit_MPU6050 mpu;
DHT dht(DHTPIN, DHTTYPE);

void Task_Sensor(void *pvParameters) {
    dht.begin(); 

    if(xSemaphoreTake(Mutex_I2C, portMAX_DELAY) == pdTRUE) {
        if (!mpu.begin()) {
            Serial.println("[ERROR] Sensor MPU6050 tidak ditemukan");
        } else {
            Serial.println("[INFO] MPU6050 Berhasil Terhubung");
            mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
            mpu.setGyroRange(MPU6050_RANGE_500_DEG);
            mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
        }
        xSemaphoreGive(Mutex_I2C); 
    }

    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xFrequency = pdMS_TO_TICKS(1000); 
    SensorData rawData;

    for(;;) {
        // baca MPU6050
        if(xSemaphoreTake(Mutex_I2C, portMAX_DELAY) == pdTRUE) {
            sensors_event_t a, g, temp;
            mpu.getEvent(&a, &g, &temp); 
            rawData.tilt_angle = abs(a.acceleration.x * 9.0); 
            xSemaphoreGive(Mutex_I2C); 
        }

        // baca DHT22
        float h = dht.readHumidity();
        if (isnan(h)) {
            rawData.soil_moisture = 0; 
        } else {
            rawData.soil_moisture = h;
        }

        xQueueSend(Queue_Sensor, &rawData, pdMS_TO_TICKS(10));
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}