/**
* @file main.cpp
* @brief Main source file for a Pico FreeRTOS SMP Project
* @author Charles Waldron (waldroc1@my.erau.edu)
* @date 12/20/2026
* @version 1.0.0
* 
* @details This file is supposed to outline a basic structure
* and provide a template for starting PI Pico projects with
* FreeRTOS SMP.
*
* Included is a basic script to print out were a task is running
* from as well as blink the onboard led. This can be used to confirm
* the hardware before developing. 
*
* Once the project is downloaded from git and made into its own repository
* the `build.py` file can be deleted from the project structure as it is not
* used again.
*/


#include <cstdio>
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "AppConfig.h"

TaskHandle_t handleCore0;
TaskHandle_t handleCore1;

/**
* @brief Set up a print task on Core 0 and blink the LED
* @param void* This is required by FreeRTOS, so the Doxygen comment is unneeded
* @return void Because this is void as well, you do not need a Doxygen comment
*/
void Core0Task(void*) {
    bool state = false;

    while (true) {
        state = !state;
        gpio_put(PICO_DEFAULT_LED_PIN, state);

        printf("Running on core %u\n", get_core_num());

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/**
* @brief Set up a print task on Core 1
*/
void Core1Task(void*) {
    while(true) {
        printf("Running on core %u\n", get_core_num());

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/**
* @brief Set up the LED GPIO for use
*/
void LedInitHelper() {
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
}

/**
* @brief Main entry point for the program
*/
int main() {
    // Perform all the setup here
    stdio_init_all();

    LedInitHelper();

    // Define all the tasks here
    // These are really long, so split them across lines
    int rc0 = xTaskCreate(Core0Task,
        "core0",
        AppConfig::STACK_SIZE,
        nullptr,
        AppConfig::DEFAULT_PRIORITY,
        &handleCore0);

    if (rc0 != pdPASS) {
        panic("Core0 failed to launch\n");
    }

    int rc1 = xTaskCreate(Core1Task,
        "core1",
        AppConfig::STACK_SIZE,
        nullptr,
        AppConfig::DEFAULT_PRIORITY,
        &handleCore1);

    if (rc1 != pdPASS) {
        panic("Core1 failed to launch\n");
    }

    // Set where a handle is allowed to run
    vTaskCoreAffinitySet(handleCore0,AppConfig::CORE_0);
    vTaskCoreAffinitySet(handleCore1, AppConfig::CORE_1);

    /*
    This main task now gives execution to the scheduler and execution
    now runs all the tasks on their cores.

    Any code beyond `vTaskStartScheduler` means it failed to launch cores,
    and thus should be recovery code.
    */
    vTaskStartScheduler();

    panic("Failed to start the Scheduler\n");
}