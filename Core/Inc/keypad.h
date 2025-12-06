/*
 * keypad.h
 *
 *  Created on: May 17, 2023
 *      Author: HP
 */

#ifndef INC_KEYPAD_H_
#define INC_KEYPAD_H_
#include "stm32f1xx_hal.h"
#include "i2c-lcd.h"

#define ROW_1 GPIO_PIN_11 // A11
#define ROW_2 GPIO_PIN_10 // A10
#define ROW_3 GPIO_PIN_9  // A9
#define ROW_4 GPIO_PIN_8  // A8

#define COL_1 GPIO_PIN_15 // B15
#define COL_2 GPIO_PIN_14 // B14
#define COL_3 GPIO_PIN_13 // B13
#define COL_4 GPIO_PIN_12 // B12

char Keyscan(void);

#endif /* INC_KEYPAD_H_ */
