#ifndef ISR_HANDLER_H
#define ISR_HANDLER_H
#include <Arduino.h>
void init_ISR();
void IRAM_ATTR ISR_Darurat();
void Task_Alert(void *pvParameters);
void Trigger_Alarm();
#endif