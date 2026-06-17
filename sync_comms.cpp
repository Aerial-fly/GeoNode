#include "sync_comms.h"

SemaphoreHandle_t Mutex_I2C;
SemaphoreHandle_t Sem_Alert;
QueueHandle_t Queue_Sensor;
QueueHandle_t Queue_IoT;

void init_SyncComms() {
    Mutex_I2C = xSemaphoreCreateMutex();
    Sem_Alert = xSemaphoreCreateBinary();
    Queue_Sensor = xQueueCreate(5, sizeof(SensorData));
    Queue_IoT = xQueueCreate(5, sizeof(ProcessedData));
}

void Task_IoT(void *pvParameters) {
    ProcessedData dataToSend;
    for(;;) {
        if(xQueueReceive(Queue_IoT, &dataToSend, portMAX_DELAY) == pdTRUE) {
            Serial.print("[IoT TX] Kemiringan: ");
            Serial.print(dataToSend.tilt_angle);
            Serial.print("° | Kelembapan: ");
            Serial.print(dataToSend.soil_moisture);
            Serial.print("% | FoS: ");
            Serial.print(dataToSend.fos_value);
            Serial.print(" | Status: ");
            Serial.println(dataToSend.status);
            
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}