/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "rc522.h"
#include "string.h"
#include "i2c-lcd.h"
#include "keypad.h"
#include "flash_save.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t status;
uint8_t UID[MAX_LEN]; // Max_LEN = 16
uint8_t TagType[2];
uint8_t DATATEST[4] = {0x00, 0x00, 0x00, 0x00};
uint8_t DATA_RIGHT[3][4] = {{0x87, 0x81, 0xFA, 0x05}, {0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00}};
SaveData_t savedData;

int Password[6];
int Right[6] = {1, 1, 1, 1, 1, 1};
int c = 1; // 0 = sai, 1 = dúng
int j;
int end = 0;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_SPI1_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */
void ManHinhChinh(void)
{
    lcd_clear_display();
		HAL_Delay(10);
    lcd_goto_XY(1, 5);
    lcd_send_string("WELCOME");
    HAL_Delay(10);
    lcd_goto_XY(2, 1);
    lcd_send_string("Door is closed");		
		HAL_Delay(10);
}

void Servo_Open(void) {
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 1000); // Mo cua
}
void Servo_Close(void) {
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 500); // Dong cua
}

void Open_Door_With_IR_Sensor(void) {
		HAL_Delay(3000);
		lcd_clear_display();
    HAL_Delay(10);
    lcd_send_string("CUA DANG MO");
    Servo_Open(); // M? c?a

    uint32_t start_time = HAL_GetTick(); // Th?i gian b?t d?u m? c?a
    uint32_t last_time_with_person = start_time; // Th?i gian l?n cu?i cùng có ngu?i

    while (1) {
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == 0) { // N?u có ngu?i (m?c 1)
            last_time_with_person = HAL_GetTick(); // C?p nh?t th?i gian có ngu?i
        }
        
        // Ki?m tra n?u c?a dã m? hon 10 giây và không có ngu?i
        if (HAL_GetTick() - last_time_with_person > 10000) {
            Servo_Close(); // Ðóng c?a n?u không có ngu?i sau 10 giây
            break;
        }

        // Ki?m tra th?i gian c?a dã m? d? 10 giây mà không có ngu?i, s? dóng c?a
        if (HAL_GetTick() - start_time >= 10000 && HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == 1) {
						HAL_Delay(3000);
						lcd_clear_display();
						HAL_Delay(10);
            Servo_Close(); // Ðóng c?a n?u không có ngu?i
            break;
        }
    }
}

void Buzzer(int Time, int Loop)
{
	uint8_t i;
	for (i = 0; i < Loop; i++) {
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
		HAL_Delay(Time);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
		HAL_Delay(Time);
	}
}

void Check_Open_Door(void)
{
    while (1)
    {
        // CAM BIEN
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1) == 0)  
        {
            lcd_goto_XY(2,0);
            lcd_send_string("Loai bo vat can!");
            Buzzer(70, 3);
            HAL_Delay(300);
						lcd_clear_display();
            HAL_Delay(10);
            char key = Keyscan();
            if (key == '#')
            {
                lcd_clear_display();
                lcd_send_string("HUY LENH");
                HAL_Delay(1000);
                return;
            }
        }
        else
        {
						lcd_clear_display();
            HAL_Delay(10);
            Open_Door_With_IR_Sensor();
            return;
        }
        HAL_Delay(100);
    }
}

void kiemtramatkhau(void)
{
	int i;
	for (i = 0; i < 6; i++)
	{
		if (Password[i] != Right[i])
		{
			c = 0;
		}
		else
		{
			c = c * 1;
		}
	}
}

void NhapMatKhau(void)
{
	int i;
  lcd_clear_display();
	HAL_Delay(10);
  lcd_goto_XY(1, 0);
  lcd_send_string("NHAP MAT KHAU:");
	HAL_Delay(10);
    lcd_goto_XY(2, 0);

    i = 0;
    char key;

    while (1)
    {
        key = Keyscan();
        
        if (key >= '0' && key <= '9')
        {
			if (i<6)
			{
				Password[i] = key - '0';
				lcd_send_data('*');
				i++;
			}
		}
        else if (key == '*')
        {
            if (i == 6)
            {
                kiemtramatkhau();
                if (c == 1)
                {
                    lcd_clear_display();
					HAL_Delay(10);
					lcd_goto_XY(1, 0);
					lcd_send_string("MAT KHAU DUNG");
					lcd_goto_XY(2, 0);
					lcd_send_string("MOI BAN VAO NHA");
					Buzzer(200, 1);
					Check_Open_Door();
					break;
                }
                else
                {
                    lcd_clear_display();
					HAL_Delay(10);
					lcd_goto_XY(1, 0);
					lcd_send_string("SAI MAT KHAU");
					Buzzer(70, 3);
					HAL_Delay(10);
					c = 1;
					HAL_Delay(2000);
					break;
                }
            }
            else if (i<6)
            {
                lcd_clear_display();
								HAL_Delay(10);
                lcd_send_string("QUA NGAN!");
								Buzzer(70, 3);
								HAL_Delay(2000);
								break;
            }
		}
        else if (key == '#')
        {
            lcd_clear_display();
						HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            break;
        }
    }
}
void DoiMatKhau(void)
{
    int temp[6];
    char key;
	int i;
    lcd_clear_display();
	HAL_Delay(10);
    lcd_send_string("MAT KHAU CU:");
	HAL_Delay(10);
    lcd_goto_XY(2, 0);
	i = 0;
    while (1)
    {
        key = Keyscan();
        if (key >= '0' && key <= '9')
        {
			if(i<6)
			{
				temp[i] = key - '0';
				lcd_send_data('*');
				i++;
			}
        }
        else if (key == '*')
        {
            if (i == 6)
            {
				int correct = 1;
                for (int j = 0; j < 6; j++)
                {
                    if (temp[j] != Right[j]) { correct = 0; break; }
                }
                if (correct==1) 
								{
									Buzzer(200, 1);
									break;
								}
                else
                {
                    lcd_clear_display();
										HAL_Delay(10);
                    lcd_send_string("SAI MAT KHAU");
										Buzzer(70, 3);
                    HAL_Delay(2000);
                    correct = 1;
                    return;
                }
            }
            else if (i<6)
            {
                lcd_clear_display();
								HAL_Delay(10);
                lcd_send_string("QUA NGAN!");
								Buzzer(70, 3);
								HAL_Delay(2000);
								return;
            }
		}
        else if (key == '#')
        {
            lcd_clear_display();
			HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            return;
        }
	}
    lcd_clear_display();
	HAL_Delay(10);
    lcd_send_string("MAT KHAU MOI:");
    lcd_goto_XY(2, 0);
    i = 0;

    while (1)
    {
        key = Keyscan();
        if (key >= '0' && key <= '9')
        {
			if(i<6)
			{
				Right[i] = key - '0';
				lcd_send_data('*');
				i++;
			}
        }
        else if (key == '*')
        {
            if (i == 6)
            {
                lcd_clear_display();
								HAL_Delay(10);
                lcd_send_string("MAT KHAU DA DOI");
								memcpy(savedData.Right, Right, sizeof(Right));
								Save_To_Flash(&savedData);
								Buzzer(200, 1);
                HAL_Delay(2000);
                return;
            }
			else if (i<6)
            {
                lcd_clear_display();
								HAL_Delay(10);
                lcd_send_string("QUA NGAN");
								Buzzer(70, 3);
								HAL_Delay(2000);
								return;
            }
        }
        else if (key == '#')
        {
            lcd_clear_display();
			HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            return;
        }
    }
}

uint8_t KiemTraThe(uint8_t *uid) {
    for (int i = 0; i < 3; i++) {
        uint8_t match = 1;
        for (int j = 0; j < 4; j++) {
            if (uid[j] != DATA_RIGHT[i][j]) {
                match = 0;
                break;
            }
        }
        if (match) return i;  // tra ve vi tri the hop le
    }
    return 255; // không tìm thay the
}
void QuetThe(void) {
		lcd_clear_display();
		HAL_Delay(10);
    lcd_send_string("MOI QUET THE");
    HAL_Delay(500);
		while(1) 
		{
    if (MFRC522_Request(PICC_REQIDL, TagType) == MI_OK) {
        if (MFRC522_Anticoll(UID) == MI_OK) {
            int idx = KiemTraThe(UID);
            if (idx != 255) {
                lcd_clear_display();
								HAL_Delay(10);
                lcd_send_string("THE HOP LE!");
								Buzzer(200, 1);
                Check_Open_Door();
            } else {
                lcd_clear_display();
								HAL_Delay(10);
                lcd_send_string("SAI THE!");
								Buzzer(70, 3);
                Servo_Close();
                HAL_Delay(2000);
            }
						break;
        }
    }
				char key = Keyscan();
        if (key == '#') {   // thêm phím h?y d? thoát kh?i vùng quét
            lcd_clear_display();
						HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            break;
        }

        HAL_Delay(100); // tránh quét quá nhanh
}
}


void ThemThe(void) { 
    lcd_clear_display();
    HAL_Delay(10);
    lcd_send_string("QUET THE ADMIN");
    HAL_Delay(500);

    // B1: ki?m tra th? admin (? DATA_RIGHT[0])
    while (1) {
        if (MFRC522_Request(PICC_REQIDL, TagType) == MI_OK) {
            if (MFRC522_Anticoll(UID) == MI_OK) {
                if (memcmp(UID, DATA_RIGHT[0], 4) == 0) {
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("ADMIN CHINH XAC");
										Buzzer(200, 1);
                    HAL_Delay(1000);
                    break; // sang bu?c thêm th?
                } else {
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("ADMIN SAI!");
										Buzzer(70, 3);
                    HAL_Delay(2000);
                    return; // sai thì thoát luôn
                }
            }
        }

        char key = Keyscan();
        if (key == '#') {
            lcd_clear_display();
            HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            return;
        }
        HAL_Delay(100);
    }

    // B2: thêm th? m?i
    lcd_clear_display();
    HAL_Delay(10);
    lcd_send_string("THEM THE MOI");
    HAL_Delay(500);

    while (1) {
        if (MFRC522_Request(PICC_REQIDL, TagType) == MI_OK) {
            if (MFRC522_Anticoll(UID) == MI_OK) {
                int idx = KiemTraThe(UID);
                if (idx != 255) {
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("THE DA TON TAI!");
										Buzzer(70, 3);
                    HAL_Delay(2000);
                } else {
                    uint8_t added = 0;
                    for (int i = 1; i < 3; i++) {   // ? b?t d?u t? slot 1, slot 0 là admin
                        if (DATA_RIGHT[i][0] == 0x00 && DATA_RIGHT[i][1] == 0x00 &&
                            DATA_RIGHT[i][2] == 0x00 && DATA_RIGHT[i][3] == 0x00) {
                            memcpy(DATA_RIGHT[i], UID, 4);
                            lcd_clear_display();
                            HAL_Delay(10);
                            lcd_send_string("THEM THANH CONG!");
														memcpy(savedData.DATA_RIGHT, DATA_RIGHT, sizeof(DATA_RIGHT));
														Save_To_Flash(&savedData);
														Buzzer(200, 1);
                            HAL_Delay(2000);
                            added = 1;
                            break;
                        }
                    }
                    if (added == 0) {
                        lcd_clear_display();
                        HAL_Delay(10);
                        lcd_send_string("BO NHO DA DAY!");
												Buzzer(70, 3);
                        HAL_Delay(2000);
                    }
                }
                break;
            }
        }

        char key = Keyscan();
        if (key == '#') {
            lcd_clear_display();
            HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            break;
        }
        HAL_Delay(100);
    }
}

void XoaThe(void) {
    lcd_clear_display();
    HAL_Delay(10);
    lcd_send_string("QUET THE ADMIN");
    HAL_Delay(500);

    // B1: b?t bu?c qu?t admin
    while (1) {
        if (MFRC522_Request(PICC_REQIDL, TagType) == MI_OK) {
            if (MFRC522_Anticoll(UID) == MI_OK) {
                if (memcmp(UID, DATA_RIGHT[0], 4) == 0) {
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("ADMIN CHINH XAC");
										Buzzer(200, 1);
                    HAL_Delay(1000);
                    break;
                } else {
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("ADMIN SAI");
										Buzzer(70, 3);
                    HAL_Delay(2000);
                    return;
                }
            }
        }
        char key = Keyscan();
        if (key == '#') {
            lcd_clear_display();
            HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            return;
        }
        HAL_Delay(100);
    }

    // B2: qu?t th? c?n xóa
    lcd_clear_display();
    HAL_Delay(10);
    lcd_send_string("QUET THE CAN XOA");
    HAL_Delay(500);

    while (1) {
        if (MFRC522_Request(PICC_REQIDL, TagType) == MI_OK) {
            if (MFRC522_Anticoll(UID) == MI_OK) {
                int idx = KiemTraThe(UID);
                if (idx == 0) {
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("KHONG XOA ADMIN!");
										Buzzer(70, 3);
                    HAL_Delay(2000);
                } else if (idx != 255) {
                    memset(DATA_RIGHT[idx], 0x00, 4);  // xóa th?
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("XOA THANH CONG");
										memcpy(savedData.DATA_RIGHT, DATA_RIGHT, sizeof(DATA_RIGHT));
                    Save_To_Flash(&savedData);
										Buzzer(200, 1);
                    HAL_Delay(2000);
                } else {
                    lcd_clear_display();
                    HAL_Delay(10);
                    lcd_send_string("KHONG CO THE");
										Buzzer(70, 3);
                    HAL_Delay(2000);
                }
                break;  // thoát sau khi x? lý
            }
        }
        char key = Keyscan();
        if (key == '#') {
            lcd_clear_display();
            HAL_Delay(10);
            lcd_send_string("HUY LENH");
            HAL_Delay(2000);
            break;
        }
        HAL_Delay(100);
    }
}


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
	Load_From_Flash(&savedData);

// N?u flash chua ghi gì thì t?o d? li?u m?c d?nh
if (savedData.Right[0] == 0xFFFFFFFF || savedData.Right[0] == 0x00) {
    memcpy(savedData.DATA_RIGHT, DATA_RIGHT, sizeof(DATA_RIGHT));
    memcpy(savedData.Right, Right, sizeof(Right));
    Save_To_Flash(&savedData);
} else {
    memcpy(DATA_RIGHT, savedData.DATA_RIGHT, sizeof(DATA_RIGHT));
    memcpy(Right, savedData.Right, sizeof(Right));
}

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_SPI1_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
	MFRC522_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
	Servo_Close();
	MFRC522_Init();
	lcd_init();
  ManHinhChinh();
  while (1)
  {
		char key = Keyscan();

        if (key == 'A')
        {
            NhapMatKhau();
            ManHinhChinh();
        }
        else if (key == 'B')
        {
            DoiMatKhau();
            ManHinhChinh();
        }
        else if (key == 'C')
        {
            QuetThe();
            ManHinhChinh();
        }
				else if (key == 'D')
        {
						ThemThe();
            ManHinhChinh();
        }
				else if (key == '#')
        {
						XoaThe();
            ManHinhChinh();
        }
    }
}
	
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  /* USER CODE END 3 */

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 15;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 9999;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10
                          |GPIO_PIN_11, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_11, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA1 */
  GPIO_InitStruct.Pin = GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PA4 PA8 PA9 PA10
                           PA11 */
  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10
                          |GPIO_PIN_11;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB11 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_11;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PB12 PB13 PB14 PB15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
