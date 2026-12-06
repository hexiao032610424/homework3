#ifndef APP_H
#define APP_H

#include "main.h"

extern UART_HandleTypeDef huart1;
extern TIM_HandleTypeDef  htim2;
extern TIM_HandleTypeDef  htim3;
extern volatile int Collact_Finish;
extern uint8_t best_len;
extern char *best;

void servo_set_angle(uint8_t deg);
void proto_feed(uint8_t *b);
void Data_Collact_Reset(void);
void Data_Collact(uint8_t b);
void Best_Sellect(void);

#endif
