#include "definitions.h"

extern "C" void app_main()
{
    esp_task_wdt_deinit();
    vTaskDelay(pdMS_TO_TICKS(1000));

    prev = esp_timer_get_time();

    while (1)
    {
        current = esp_timer_get_time();

        if (current - prev >= dt_us)
        {
            prev = current;

            message_length = uart.available();
            if (message_length)
            {
                uart.read(message, message_length);
                message[message_length] = '\0';
                sscanf(message, "%f", &velocity);

                int mensaje = sprintf(response, "%.2f\n", velocity);
                uart2.write(response, mensaje);
            }
        }
    }
}
