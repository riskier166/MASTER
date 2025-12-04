#include "definitions.h"

void send_message(int dir, int buzzer); //Función mensajera xdxd
void setups();

extern "C" void app_main()
{
    esp_task_wdt_deinit();
    setups();
    while (true)
    {
        current = esp_timer_get_time();
        if (current - prev >= dt_us)
        {
            prev = current;
            // Inicializador
            if (button.get() == 1)
            {
                counter++;
            }
            // MÁQUINA DE ESTADOS
            if (counter > 1)
            {
                switch (estado)
                {
                // ------------------------------------------
                case CASO_IDLE:
                    case_start_time = current;
                    estado = CASO_ACCION1;
                    break;

                // ------------------------------------------
                case CASO_ACCION1:
                    // Acción durante 2 segundos
                    send_message(1, 0);

                    if (current - case_start_time >= 2000000)
                    {
                        case_start_time = current;
                        estado = CASO_ACCION2;
                    }
                    break;

                // ------------------------------------------
                case CASO_ACCION2:
                    // Acción durante 1 segundo
                    send_message(0, 80);

                    if (current - case_start_time >= 1000000)
                    {
                        estado = CASO_FIN;
                    }
                    break;

                // ------------------------------------------
                case CASO_FIN:
                    send_message(0, 0);   // terminar
                    counter = 0;
                    estado = CASO_IDLE;
                    break;
                }
            }
        }
    }
}

void setups()
{
    vTaskDelay(pdMS_TO_TICKS(1000));
    button.setup(18, GPI);
    prev = esp_timer_get_time();
}

void send_message(int dir, int buzzer)
{
    sscanf(message, "%d,%d\n", &dir, &buzzer);
    int len = sprintf(response, "%d,%d\n", dir, buzzer);
    uart2.write(response, len);
}
