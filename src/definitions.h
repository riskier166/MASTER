#pragma once
#include <esp_timer.h>
#include <esp_task_wdt.h>
#include <SimpleUART.h>
#include <SimpleGPIO.h>

#define RX 17
#define TX 16

SimpleUART uart(115200);
SimpleUART uart2(9600, UART_NUM_2, TX, RX);
uint64_t current = 0, prev = 0, dt_us = 10000;

uint8_t message_length, message_length2;
float velocity;

char message[128];
char response[128];
int read_bytes;
