#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <stdint.h>
#include <esp_log.h>

//Logging tag
static const char *TAG = "Isla";/*The static keyword limits the 
                                    symbol’s visibility to the current file, 
                                    while const ensures the string is stored 
                                    in read-only memory instead of consuming RAM.*/

/*task function prototype in freertos*/
void vTask1( void *pvParameters);
void vTask2( void *pvParameters);

// Global variables
int32_t stack_variable_task1 = 0;
int32_t stack_variable_task2 = 0;


// Task1 and task2 function definitions
void vTask1(void *pvParameters)
{
    while (1)
    {
        // Increment the variable
        stack_variable_task1 = stack_variable_task1 + 1;

        // Display the current value
        ESP_LOGI(TAG, "stack_variable_task1 = %ld",
                 (long)stack_variable_task1);

        // Delay task for 1000 milliseconds
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    // Delete task if it ever exits the loop
    vTaskDelete(NULL);
}

// Task1 and task2 function definitions
void vTask2(void *pvParameters)
{
    while (1)
    {
        // Increment the variable
        stack_variable_task2 = stack_variable_task2 + 1;

        // Display the current value
        ESP_LOGI(TAG, "stack_variable_task2 = %ld",
                 (long)stack_variable_task2);

        // Delay task for 1000 milliseconds
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    // Delete task if it ever exits the loop
    vTaskDelete(NULL);
}
void app_main(void)
{
    // task1 creation
    BaseType_t result1 = xTaskCreate(vTask1, "Task Function 1", 2048, NULL, 1, NULL);

    // Check whether task creation succeeded
    if (result1 != pdPASS)
    {
        ESP_LOGE(TAG, "Failed to create task");
    }

    // task2 creation
    BaseType_t result2 = xTaskCreate(vTask2, "Task Function 2", 2048, NULL, 1, NULL);

    // Check whether task creation succeeded
    if (result2 != pdPASS)
    {
        ESP_LOGE(TAG, "Failed to create task");
    }
   
}
/*I (246) main_task: Started on CPU0
I (246) main_task: Calling app_main()
I (246) Isla: stack_variable_task1 = 1
I (246) main_task: Returned from app_main()
I (256) Isla: stack_variable_task2 = 1
I (1246) Isla: stack_variable_task1 = 2
I (1256) Isla: stack_variable_task2 = 2
I (2246) Isla: stack_variable_task1 = 3
I (2256) Isla: stack_variable_task2 = 3*/