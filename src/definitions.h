#ifndef __DEFINITIONS_H__
#define __DEFINITIONS_H__

#include <stdio.h>
#include <SimplePWM.h>
#include <SimpleGPIO.h>
#include <SimpleADC.h>
#include <SimpleTimer.h> 
#include <SimpleUART.h>
#include <esp_timer.h>
#include <esp_task_wdt.h>

// while Timer Stuff
SimpleTimer timer;
bool flag = false;
uint64_t dt_us = 10000; // 10 ms

// UART communication ESP-ESP stuff 
uint8_t TX_RX[] = {17, 16}; // TX, RX
SimpleUART uart_esp(9600,UART_NUM_2,TX_RX[0],TX_RX[1]);
uint8_t message_length_esps;
uint8_t message_length;
char message[128],response[128];
int read_bytes;
int angle, velocity;


#endif // __DEFINITIONS_H__