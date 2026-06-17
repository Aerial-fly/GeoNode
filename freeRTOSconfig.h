#ifndef FREERTOS_CONFIG_H 

#define FREERTOS_CONFIG_H 

 

//Pengaturan Mode Penjadwalan (Preemptive) 

#define configUSE_PREEMPTION                    1 

#define configUSE_TIME_SLICING                  1 

 

// 2. Pengaturan CPU dan Tick Rate 

#define configCPU_CLOCK_HZ                      ( 160000000UL ) // ESP32 160MHz 

#define configTICK_RATE_HZ                      ( ( TickType_t ) 1000 ) // 1 Tick = 1 ms 

 

//Pengaturan Manajemen Memori (Heap_4) 

#define configSUPPORT_DYNAMIC_ALLOCATION        1 

#define configTOTAL_HEAP_SIZE                   ( ( size_t ) ( 16 * 1024 ) ) // 16 KB 

 

//Pengaturan Task dan Prioritas 

#define configMAX_PRIORITIES                    ( 5 ) // Maksimal 5 level (0-4) 

#define configMINIMAL_STACK_SIZE                ( ( uint16_t ) 128 ) 

#define configMAX_TASK_NAME_LEN                 ( 16 ) 

 

//Pengaturan Fitur Sinkronisasi & Komunikasi 

#define configUSE_MUTEXES                       1 

#define configUSE_COUNTING_SEMAPHORES           1 

#define configUSE_QUEUE_SETS                    1 

 

//Fitur Pengujian & Debugging 

#define configCHECK_FOR_STACK_OVERFLOW          2 

#define configGENERATE_RUN_TIME_STATS           0 

 

//Pengaturan Fitur IoT & Sleep Mode 

#define configUSE_TICKLESS_IDLE                 1  

 

#endif 