#include "isr_handler.h"
#include "sync_comms.h" 

#define PIN_INTERRUPT 2
#define PIN_LED_ALARM 4
#define PIN_BUZZER    5

void init_ISR() {
    pinMode(PIN_INTERRUPT, INPUT_PULLUP);
    pinMode(PIN_LED_ALARM, OUTPUT);
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_LED_ALARM, LOW);
    digitalWrite(PIN_BUZZER, LOW);
    
    attachInterrupt(digitalPinToInterrupt(PIN_INTERRUPT), ISR_Darurat, FALLING);
    xTaskCreate(Task_Alert, "Task_Alert", 1024, NULL, 4, NULL); 
}

void IRAM_ATTR ISR_Darurat() {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if(Sem_Alert != NULL) {
        xSemaphoreGiveFromISR(Sem_Alert, &xHigherPriorityTaskWoken);
    }
    if (xHigherPriorityTaskWoken == pdTRUE) {
        portYIELD_FROM_ISR();
    }
}

void Trigger_Alarm() {
    if(Sem_Alert != NULL) {
        xSemaphoreGive(Sem_Alert);
    }
}

void Task_Alert(void *pvParameters) {
    for(;;) {
        if(xSemaphoreTake(Sem_Alert, portMAX_DELAY) == pdTRUE) {
            Serial.println("[CRITICAL] PERGESERAN LERENG EKSTREM TERDETEKSI");
            digitalWrite(PIN_LED_ALARM, HIGH);
            digitalWrite(PIN_BUZZER, HIGH);
            vTaskDelay(pdMS_TO_TICKS(5000));
            digitalWrite(PIN_LED_ALARM, LOW);
            digitalWrite(PIN_BUZZER, LOW);
            Serial.println("[INFO] Kondisi sistem dikembalikan ke normal");
            xQueueReset(Sem_Alert);
        }
    }
}