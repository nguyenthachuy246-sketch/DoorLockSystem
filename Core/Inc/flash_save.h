#ifndef __FLASH_SAVE_H
#define __FLASH_SAVE_H

#include "stm32f1xx_hal.h"
#include <string.h>

#define FLASH_PAGE_ADDRESS 0x0800FC00  // Page cuối cùng (1KB) của STM32F103C8T6

typedef struct {
    uint8_t DATA_RIGHT[3][4];  // UID các thẻ RFID hợp lệ
    int Right[6];              // Mật khẩu
} SaveData_t;

void Save_To_Flash(SaveData_t *data);
void Load_From_Flash(SaveData_t *data);

#endif
