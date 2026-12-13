#define RCGCGPIO (*((unsigned int *)0x400FE608U)) // Run-Mode Clock Gating Control Register for GPIO

#define GPIOF_BASE 0x40025000U
#define GPIOF_DIR (*((unsigned int *)(GPIOF_BASE + 0x400U))) // pin direction register; 0x400U is the offset
#define GPIOF_DEN (*((unsigned int *)(GPIOF_BASE + 0x51CU))) // digital enable
#define GPIOF_DATA (*((unsigned int *)(GPIOF_BASE + 0x3FCU)))

#define GPIO_PORTB_DATA_R       (*((volatile uint32_t *)0x400053FC))

int main(void) {
    RCGCGPIO = 0x20U; // enable clock for GPIO F
    GPIOF_DIR = 0xEU; // Set pins 1,2 and 3 as outputs
    GPIOF_DEN = 0xEU; // set the GPIO digital function

    while (1){ // infinet loop 
        GPIOF_DATA = 0x02U; // RED LED turning ON by seting bit  to 1
        
        int volatile counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
        
        GPIOF_DATA = 0x00U; // RED LED turning OFF by seting bit  to 0
        
        counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
    }
    return 0;
}
