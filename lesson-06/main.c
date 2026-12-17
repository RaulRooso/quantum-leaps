#include <stdint.h>
#include "tm4c123gh6pm.h"

int main() {
    unsigned int a = 0x5A5A5A5A;
    unsigned int b = 0xDEADBEEF;
    unsigned int c;

    c = a | b;  // OR
    c = a & b;  // AND
    c = a ^ b;  // exclusive OR
    c = ~b;     // NOT
    c = b >> 1; // right-shift
    c = b << 3; // left-shift

    int x = 1024;
    int y = -1024;
    int z;

    z = x >> 3;
    z = y >> 3;




    SYSCTL_RCGCGPIO_R = 0x20U; // enable clock for GPIO F
    GPIO_PORTF_DIR_R = 0xEU; // Set pins 1,2 and 3 as outputs
    GPIO_PORTF_DEN_R = 0xEU; // set the GPIO digital function

    while (1){ // infinet loop 
        GPIO_PORTF_DATA_R = 0x02U; // RED LED turning ON by seting bit  to 1
        
        int volatile counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
        
        GPIO_PORTF_DATA_R = 0x00U; // RED LED turning OFF by seting bit  to 0
        
        counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
    }
    return 0;
}
