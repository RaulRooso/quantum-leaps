int main(void) {
    int counter = 0;
    int odd = 0;
    int even = 0;
    while (counter < 21) {
        if ((counter & 1) != 0) {
            ++odd;
        }
        else {
            ++even;
        }
        ++counter;
    }
    return 0;
}