#ifndef GPIO_API_HPP
#define GPIO_API_HPP

int gpioInit(void);
void pinMode(int id);
void digitalWrite(int id, int value);
int  digitalRead(int id);

#endif
