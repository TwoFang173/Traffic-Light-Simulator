/**************************************************************
* Class:: CSC-615-01 Spring 2024
* Name:: Nicholas Blackson
* Student ID:: 923752775
* Github-Name:: TwoFang173
* Project:: Assignment 1 - Traffic Light
*
* File:: assignment1pigpio.c
*
* Description:: traffic light simulation using PiGPIO library. Features
* Green, Yellow, and Red leds that cycle 6s, 1.5s, 5s respectively. 
* Cycle repeats 3 times.
**************************************************************/

#include <stdio.h>
#include <pigpio.h>
#include <unistd.h>

// GPIO pin assignments (BCM numbering)
#define GREEN_LED 17
#define YELLOW_LED 27
#define RED_LED 22

// Traffic light timings (seconds)
#define GREEN_TIME 6
#define YELLOW_TIME 1.5
#define RED_TIME 5
#define CYCLES 3    // number of cycles 

// main
int main(void) {
    // sanity check imports for GPIO
    if (gpioInitialise() < 0) {
        fprintf(stderr, "Failed to initialize PiGPIO library\n");
        return 1;
    }

    // Set LED pins as output
    gpioSetMode(GREEN_LED, PI_OUTPUT);
    gpioSetMode(YELLOW_LED, PI_OUTPUT);
    gpioSetMode(RED_LED, PI_OUTPUT);

    gpioWrite(GREEN_LED, 0);
    gpioWrite(YELLOW_LED, 0);
    gpioWrite(RED_LED, 0);

    printf("Starting Traffic Light Simulation (PiGPIO)...\n");

    for (int cycle = 0; cycle < CYCLES; cycle++) {
        // Green
        gpioWrite(RED_LED, 0);
        gpioWrite(GREEN_LED, 1);
        printf("Cycle %d: Green ON\n", cycle + 1);
        sleep(GREEN_TIME);

        // Yellow
        gpioWrite(GREEN_LED, 0);
        gpioWrite(YELLOW_LED, 1);
        printf("Cycle %d: Yellow ON\n", cycle + 1);
        usleep((int)(YELLOW_TIME * 1000000));   // use usleep() for fractional seconds

        // Red
        gpioWrite(YELLOW_LED, 0);
        gpioWrite(RED_LED, 1);
        printf("Cycle %d: Red ON\n", cycle + 1);
        sleep(RED_TIME);
    }

    // Turn off all LEDs
    gpioWrite(GREEN_LED, 0);
    gpioWrite(YELLOW_LED, 0);
    gpioWrite(RED_LED, 0);

    gpioTerminate();
    printf("Traffic Light Simulation Completed.\n");
    return 0;
}