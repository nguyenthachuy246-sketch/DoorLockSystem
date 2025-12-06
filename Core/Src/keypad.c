

#include "keypad.h"
#include "main.h"
#include "stm32f1xx_hal.h"

// Gi? s? các macro ROW_x, COL_x dã du?c d?nh nghia trong keypad.h

char Keyscan(void)
{
    // Thi?t l?p t?t c? các hàng lên m?c cao
    HAL_GPIO_WritePin(GPIOA, ROW_1, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, ROW_2, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, ROW_3, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, ROW_4, GPIO_PIN_SET);

    // Quét t?ng hàng
    // Hàng 1
    HAL_GPIO_WritePin(GPIOA, ROW_1, GPIO_PIN_RESET);
    if (!(HAL_GPIO_ReadPin(GPIOB, COL_1))) 
		{ 
			while(!(HAL_GPIO_ReadPin(GPIOB, COL_1))); 
			return '1'; 
		}
    if (!(HAL_GPIO_ReadPin(GPIOB, COL_2))) 
		{ while(!(HAL_GPIO_ReadPin(GPIOB, COL_2))); 
			return '2'; }
    if (!(HAL_GPIO_ReadPin(GPIOB, COL_3))) 
		{ while(!(HAL_GPIO_ReadPin(GPIOB, COL_3))); 
			return '3'; }
    if (!(HAL_GPIO_ReadPin(GPIOB, COL_4))) 
		{ while(!(HAL_GPIO_ReadPin(GPIOB, COL_4))); 
			return 'A'; }
    HAL_GPIO_WritePin(GPIOA, ROW_1, GPIO_PIN_SET);

    // Hàng 2
    HAL_GPIO_WritePin(GPIOA, ROW_2, GPIO_PIN_RESET);
    if (!HAL_GPIO_ReadPin(GPIOB, COL_1)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_1)); 
			return '4'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_2)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_2)); 
			return '5'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_3)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_3)); 
			return '6'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_4)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_4)); 
			return 'B'; }
    HAL_GPIO_WritePin(GPIOA, ROW_2, GPIO_PIN_SET);

    // Hàng 3
    HAL_GPIO_WritePin(GPIOA, ROW_3, GPIO_PIN_RESET);
    if (!HAL_GPIO_ReadPin(GPIOB, COL_1)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_1)); 
			return '7'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_2)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_2)); 
			return '8'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_3)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_3)); 
			return '9'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_4)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_4)); 
			return 'C'; }
    HAL_GPIO_WritePin(GPIOA, ROW_3, GPIO_PIN_SET);

    // Hàng 4
    HAL_GPIO_WritePin(GPIOA, ROW_4, GPIO_PIN_RESET);
    if (!HAL_GPIO_ReadPin(GPIOB, COL_1)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_1)); 
			return '*'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_2)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_2)); 
			return '0'; }
    if (!HAL_GPIO_ReadPin(GPIOB, COL_3)) 
		{ while(!HAL_GPIO_ReadPin(GPIOB, COL_3)); 
			return '#'; }
    if (!(HAL_GPIO_ReadPin(GPIOB, COL_4))) 
			{ while(!(HAL_GPIO_ReadPin(GPIOB, COL_4))); 
				return 'D'; 
			}
    HAL_GPIO_WritePin(GPIOA, ROW_4, GPIO_PIN_SET);

    return 0; // Không b?m phím nào
}
