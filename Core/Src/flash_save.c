#include "flash_save.h"

void Save_To_Flash(SaveData_t *data) {
    HAL_FLASH_Unlock();

    // Xóa trang Flash trước khi ghi
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t PageError;
    EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.PageAddress = FLASH_PAGE_ADDRESS;
    EraseInitStruct.NbPages = 1;
    HAL_FLASHEx_Erase(&EraseInitStruct, &PageError);

    // Ghi từng word (4 byte)
    uint32_t *p = (uint32_t *)data;
    for (uint32_t i = 0; i < sizeof(SaveData_t)/4; i++) {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, FLASH_PAGE_ADDRESS + i*4, p[i]);
    }

    HAL_FLASH_Lock();
}

void Load_From_Flash(SaveData_t *data) {
    uint32_t *p = (uint32_t *)FLASH_PAGE_ADDRESS;
    memcpy(data, p, sizeof(SaveData_t));
}
