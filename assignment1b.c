/**************************************************************
* Class:: CSC-615-01 Spring 2024
* Name:: Nicholas Blackson
* Student ID:: 923752775
* Github-Name:: TwoFang173
* Project:: Assignment 1 - Traffic Light
*
* File:: assignment1b.c
*
* Description:: traffic light simulation using direct register acccess. 
* Features Green, Yellow, and Red leds that cycle 6s, 1.5s, 5s respectively. 
* Cycle repeats 3 times.
* credit to: https://elinux.org/RPi_GPIO_Code_Samples#Direct_register_access
**************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>   
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>

// Physical address of GPIO registers for Raspberry Pi 4
// Access from ARM Running Linux
#define BCM2711_PERI_BASE 0xFE000000
#define GPIO_BASE (BCM2711_PERI_BASE + 0x200000)

#define BLOCK_SIZE (4*1024)
#define PAGE_SIZE (4*1024)

// Traffic light pins (BCM numbering)
#define GREEN_LED 17
#define YELLOW_LED 27
#define RED_LED 22

// Traffic light timings
#define GREEN_TIME 6
#define YELLOW_TIME 1.5
#define RED_TIME 5
#define CYCLES 3

int  mem_fd;
void *gpio_map;
volatile unsigned *gpio;  // Pointer to mapped GPIO memory for I/O access

// GPIO setup macros. Always use INP_GPIO(x) before using OUT_GPIO(x) or SET_GPIO_ALT(x,y)
    // credit to: https://elinux.org/RPi_GPIO_Code_Samples#Direct_register_access for these macros
#define INP_GPIO(g) *(gpio+((g)/10)) &= ~(7<<(((g)%10)*3))
#define OUT_GPIO(g) *(gpio+((g)/10)) |=  (1<<(((g)%10)*3))
#define SET_GPIO_ALT(g,a) *(gpio+(((g)/10))) |= (((a)<=3?(a)+4:(a)==4?3:2)<<(((g)%10)*3))

#define GPIO_SET *(gpio+7)  // sets   bits which are 1 ignores bits which are 0
#define GPIO_CLR *(gpio+10) // clears bits which are 1 ignores bits which are 0

#define GET_GPIO(g) (*(gpio+13)&(1<<g)) // 0 if LOW, (1<<g) if HIGH

#define GPIO_PULL *(gpio+37) // Pull up/pull down
#define GPIO_PULLCLK0 *(gpio+38) // Pull up/pull down clock

// setup direct register access to GPIO
    // credit to: https://elinux.org/RPi_GPIO_Code_Samples#Direct_register_access for mmap and mem_fd setup
void setup_gpio() {
    mem_fd = open("/dev/gpiomem", O_RDWR | O_SYNC);
    if (mem_fd < 0) {
        perror("open(/dev/gpiomem) failed");
        exit(1);
    }

    // map GPIO registers into user virtual address space
    gpio_map = mmap(
        NULL,             // Any adddress in our space will do
        BLOCK_SIZE,       // Map length
        PROT_READ|PROT_WRITE, // Enable reading & writting to mapped memory
        MAP_SHARED,       // Shared with other processes
        mem_fd,           // File to map
        GPIO_BASE         // Offset to GPIO peripheral
    );

    close(mem_fd); // No need to keep mem_fd open after mmap

    if (gpio_map == MAP_FAILED) {
        perror("mmap failed");
        exit(1);
    }

    // Always use volatile pointer!
    gpio = (volatile unsigned *)gpio_map;

    // Set pins as output (must use input first)
    INP_GPIO(GREEN_LED);
    INP_GPIO(YELLOW_LED);
    INP_GPIO(RED_LED);
    OUT_GPIO(GREEN_LED);
    OUT_GPIO(YELLOW_LED);
    OUT_GPIO(RED_LED);
}

// clear all bits and unmap GPIO memory
void cleanup_gpio() {
    GPIO_CLR = 1 << GREEN_LED;
    GPIO_CLR = 1 << YELLOW_LED;
    GPIO_CLR = 1 << RED_LED;
    munmap((void *)gpio, BLOCK_SIZE);
}

// main function simulating traffic light sequence using direct register access
int main(void) {
    setup_gpio();

    // clear all bits to verify start with all LEDs off
    GPIO_CLR = 1 << GREEN_LED;
    GPIO_CLR = 1 << YELLOW_LED;
    GPIO_CLR = 1 << RED_LED;

    printf("Starting Traffic Light Simulation (Direct GPIO)...\n");

    for (int cycle = 0; cycle < CYCLES; cycle++) {
        // Green
        GPIO_SET = 1 << GREEN_LED;
        GPIO_CLR = 1 << RED_LED;
        printf("Cycle %d: Green ON\n", cycle + 1);
        sleep(GREEN_TIME);

        // Yellow
        GPIO_CLR = 1 << GREEN_LED;
        GPIO_SET = 1 << YELLOW_LED;
        printf("Cycle %d: Yellow ON\n", cycle + 1);
        usleep((int)(YELLOW_TIME * 1000000));   // use usleep() for fractional seconds

        // Red
        GPIO_CLR = 1 << YELLOW_LED;
        GPIO_SET = 1 << RED_LED;
        printf("Cycle %d: Red ON\n", cycle + 1);
        sleep(RED_TIME);
    }

    cleanup_gpio();
    printf("Traffic Light Simulation Completed.\n");

    return 0;
}
