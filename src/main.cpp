#include "definitions.h"

void setups();
static void IRAM_ATTR timerISR(void *arg);

extern "C" void app_main()
{
    setups();
    while (1)
    {
        if (timer.interruptAvailable())
        {
            // Recibir mensaje
            message_length = uart_esp.available();
            if (message_length)
            {
                uart_esp.read(message, message_length);
                message[message_length] = '\0';
                sscanf(message, "%d", &velocity);
            }
            // Enviar mensaje
            int mensaje = sprintf(response, "%d\n", angle);
            uart_esp.write(response, mensaje);
        }
    }
}

static void IRAM_ATTR timerISR(void *arg)
{
    timer.setInterrupt();
}

void setups()
{
    esp_task_wdt_deinit();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // Setup while Timer
    timer.setup(timerISR, "MainTimer");
    timer.startPeriodic(dt_us);
}