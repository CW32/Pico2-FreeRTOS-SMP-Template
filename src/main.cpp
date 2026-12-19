#include <cstdio>

#include "pico/stdlib.h"

#include "FreeRTOS.h"
#include "task.h"

#include "AppConfig.h"

// --------------------------------------------------
// Task Handles
// --------------------------------------------------

TaskHandle_t ledTaskHandle = nullptr;
TaskHandle_t serialTaskHandle = nullptr;

// --------------------------------------------------
// LED Task
// --------------------------------------------------

void ledTask(void*)
{
    bool state = false;

    while (true)
    {
        state = !state;

        gpio_put(PICO_DEFAULT_LED_PIN, state);

        printf(
            "FreeRTOS running on Core %u\n",
            get_core_num()
        );

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

// --------------------------------------------------
// Serial Task
// --------------------------------------------------

void serialTask(void*)
{
    while (true)
    {
        printf(
            "FreeRTOS running on Core %u\n",
            get_core_num()
        );

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

// --------------------------------------------------
// Main
// --------------------------------------------------

int main()
{
    stdio_init_all();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    if (xTaskCreate(
            ledTask,
            "LED",
            AppConfig::STACK_SIZE,
            nullptr,
            AppConfig::DEFAULT_PRIORITY,
            &ledTaskHandle
        ) != pdPASS)
    {
        panic("LED task creation failed");
    }

    if (xTaskCreate(
            serialTask,
            "Serial",
            AppConfig::STACK_SIZE,
            nullptr,
            AppConfig::DEFAULT_PRIORITY,
            &serialTaskHandle
        ) != pdPASS)
    {
        panic("Serial task creation failed");
    }

    vTaskCoreAffinitySet(
        ledTaskHandle,
        AppConfig::CORE_0
    );

    vTaskCoreAffinitySet(
        serialTaskHandle,
        AppConfig::CORE_1
    );

    vTaskStartScheduler();

    panic("Scheduler failed to start");
}