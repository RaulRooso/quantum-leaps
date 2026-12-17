#include <stdint.h>
#include "tm4c123gh6pm.h"

#define LED_RED     (1U << 1)
#define LED_BLUE    (1U << 2)
#define LED_GREEN   (1U << 3)

int main() {

    SYSCTL_RCGCGPIO_R |= (1U << 5); // enable clock for GPIO F
    GPIO_PORTF_DIR_R |= (LED_RED | LED_BLUE | LED_GREEN); // Set pins 1,2 and 3 as outputs
    GPIO_PORTF_DEN_R |= (LED_RED | LED_BLUE | LED_GREEN); // set the GPIO digital function

    GPIO_PORTF_DATA_R |= LED_BLUE;
    while (1){ // infinet loop 
        GPIO_PORTF_DATA_R |= LED_RED ; // RED LED turning ON by seting bit  to 1
        
        int volatile counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
        
        GPIO_PORTF_DATA_R &= ~LED_RED; // RED LED turning OFF by seting bit  to 0
        
        counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }

        GPIO_PORTF_DATA_R |= LED_GREEN; // Green LED turning ON by seting bit  to 1
        
        counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }

        // GPIO_PORTF_DATA_R &= ~LED_BLUE; // Blue LED turning OFF by seting bit  to 0
        
        // counter = 0;
        
        // while (counter < 1000000) {
        //     ++ counter;
        // }

        GPIO_PORTF_DATA_R &= ~LED_GREEN; // Green LED turning OFF by seting bit  to 0
        
        counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
    }
    return 0;
}
