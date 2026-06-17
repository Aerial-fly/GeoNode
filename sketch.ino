#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>

#include "sync_comms.h"
#include "sensor_task.h"
#include "isr_handler.h"

void Task_FoS(void *pvParameters) {
    SensorData incomingData;
    ProcessedData resultData;

    for(;;) {
        if(xQueueReceive(Queue_Sensor, &incomingData, portMAX_DELAY) == pdTRUE) {
            
            resultData.fos_value = 100.0 - (incomingData.tilt_angle * 1.5) - (incomingData.soil_moisture * 0.5);

            // Jika sangat bahaya akan panggil alarm otomatis
            if(resultData.fos_value < 20.0) {
                strcpy(resultData.status, "AWAS LONGSOR!");
                Trigger_Alarm(); // triger led & buzzer
            } else if (resultData.fos_value < 50.0) {
                strcpy(resultData.status, "WASPADA");
            } else {
                strcpy(resultData.status, "AMAN");
            }

            resultData.tilt_angle = incomingData.tilt_angle;
            resultData.soil_moisture = incomingData.soil_moisture;

            xQueueSend(Queue_IoT, &resultData, portMAX_DELAY);
        }
    }
}

void setup() {
    Serial.begin(115200);
    Wire.begin();
    Serial.println("Booting OS GeoNode");

    init_SyncComms();
    init_ISR();

    if(Mutex_I2C == NULL || Sem_Alert == NULL || Queue_Sensor == NULL || Queue_IoT == NULL) {
        Serial.println("[ERROR] Memori RTOS gagal dialokasikan");
        while(1); 
    }

    xTaskCreate(Task_Alert, "Task_Alert", 1024, NULL, 4, NULL);
    xTaskCreate(Task_Sensor, "Task_Sensor", 2048, NULL, 3, NULL); 
    xTaskCreate(Task_FoS,    "Task_FoS",    2048, NULL, 2, NULL); 
    xTaskCreate(Task_IoT,    "Task_IoT",    3072, NULL, 1, NULL); 

    Serial.println("Scheduler aktif...");
}

void loop() {
    vTaskDelete(NULL); 
}