#pragma once
#include <esp_timer.h>
#include <esp_task_wdt.h>
#include <SimpleUART.h>
#include <SimpleGPIO.h>

// Polling principal
uint64_t current = 0, prev = 0, dt_us = 10000;

// Enum de estados
enum Caso {
    CASO_IDLE = 0,
    CASO_ACCION1,
    CASO_ACCION2,
    CASO_FIN
};
Caso estado = CASO_IDLE;
uint64_t case_start_time = 0; // Temporizador por estado

// UART ESP's
uint8_t uart_pins[2]={16,17};
SimpleUART uart2(9600, UART_NUM_2, uart_pins[0], uart_pins[1]);
uint8_t message_length, message_length2;
int velocity, angle;
char message[128], response[128];
int read_bytes, counter, caso;

// GPIO
SimpleGPIO button;
