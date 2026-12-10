int main(void) {
    *((unsigned int *)0x400FE608U) = 0x20U; // turn GPIO F register on
    *((unsigned int *)0x40025400U) = 0xEU; // GPIO F pin direction register setup to set it as output
    *((unsigned int *)0x4002551CU) = 0xEU; // set the GPIO digital function

    while (1){ // infinet loop 
        *((unsigned int *)0x400253FCU) = 0x02U; // RED LED turning ON by seting bit  to 1
        
        int counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
        
        *((unsigned int *)0x400253FCU) = 0x00U; // RED LED turning OFF by seting bit  to 0
        
        counter = 0;
        
        while (counter < 1000000) {
            ++ counter;
        }
    }
    return 0;
}
