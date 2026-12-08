/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "i2s.h"
#include "spi.h"
#include "usart.h"
#include "usb_host.h"
#include "gpio.h"
#include "usbh_hid.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint32_t lastLedTick = 0;
uint8_t ledIndex = 0;

const uint16_t ledPins[4] = {
    GPIO_PIN_12,  // Green
    GPIO_PIN_13,  // Orange
    GPIO_PIN_14,  // Red
    GPIO_PIN_15   // Blue
};

uint8_t nextionRx[128] = {0};
uint16_t nextionRxLen = 0;
HAL_StatusTypeDef nextionStatus;


// Nextion Touch Event
uint8_t rxByte;
uint8_t touchPacket[7];
uint8_t rxIndex = 0;

volatile uint8_t touchEvent = 0;

uint32_t touchCount = 0;
char lcdCmd[64];


// PS4 Joystick Data
uint8_t ps4LX = 128;
uint8_t ps4LY = 128;
uint8_t ps4RX = 128;
uint8_t ps4RY = 128;

uint32_t ps4LastReportTick = 0;
uint32_t ps4ReportCount = 0;

uint32_t lastLcdTick = 0;

uint8_t ps4Connected = 0;

uint8_t lastLX = 128;
uint8_t lastLY = 128;
uint8_t lastRX = 128;
uint8_t lastRY = 128;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_USB_HOST_Process(void);

/* USER CODE BEGIN PFP */
void Nextion_SendCommand(const char *cmd);
void PS4_UpdateLCD(void);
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

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_I2S3_Init();
  MX_SPI1_Init();
  MX_USB_HOST_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  HAL_Delay(1000);

  // Check Nextion communication
  uint8_t cmd[] = "connect\xFF\xFF\xFF";

  HAL_UART_Transmit(&huart2, cmd, sizeof(cmd)-1, 100);

  nextionStatus = HAL_UART_Receive(
      &huart2, nextionRx, sizeof(nextionRx)-1, 1000);

  nextionRxLen = sizeof(nextionRx)-1 - huart2.RxXferCount;

  // Initialize Nextion display
  Nextion_SendCommand("dim=100");
  Nextion_SendCommand("page 0");
  Nextion_SendCommand("n0.val=0");

  HAL_UART_Receive_IT(&huart2, &rxByte, 1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    MX_USB_HOST_Process();

    /* USER CODE BEGIN 3 */

    PS4_UpdateLCD();

    // Process Nextion Touch Event
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint8_t event = touchEvent;
    touchEvent = 0;

    __set_PRIMASK(primask);

    if (event == 4)
    {
        touchCount++;

        snprintf(lcdCmd, sizeof(lcdCmd),
                 "n0.val=%lu", (unsigned long)touchCount);

        Nextion_SendCommand(lcdCmd);
    }
    else if (event == 5)
    {
        touchCount = 0;

        Nextion_SendCommand("n0.val=0");
    }

    // LED Chaser
    if (HAL_GetTick() - lastLedTick >= 250)
    {
        lastLedTick = HAL_GetTick();

        // Turn off all LEDs
        HAL_GPIO_WritePin(GPIOD,
            GPIO_PIN_12 | GPIO_PIN_13 |
            GPIO_PIN_14 | GPIO_PIN_15,
            GPIO_PIN_RESET);

        // Turn on current LED
        HAL_GPIO_WritePin(GPIOD,
            ledPins[ledIndex], GPIO_PIN_SET);

        // Move to next LED
        ledIndex = (ledIndex + 1) % 4;
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void Nextion_SendCommand(const char *cmd)
{
    uint8_t end[3] = {0xFF, 0xFF, 0xFF};

    HAL_UART_Transmit(&huart2,
        (uint8_t *)cmd, strlen(cmd), 100);

    HAL_UART_Transmit(&huart2, end, 3, 100);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        // Find packet start
        if (rxIndex == 0 && rxByte != 0x65)
        {
            HAL_UART_Receive_IT(&huart2, &rxByte, 1);
            return;
        }

        touchPacket[rxIndex++] = rxByte;

        // Complete 7-byte packet
        if (rxIndex >= 7)
        {
            if (touchPacket[0] == 0x65 &&
                touchPacket[1] == 0x00 &&
                touchPacket[3] == 0x00 &&
                touchPacket[4] == 0xFF &&
                touchPacket[5] == 0xFF &&
                touchPacket[6] == 0xFF)
            {
                touchEvent = touchPacket[2];
            }

            rxIndex = 0;
        }

        // Enable next byte reception
        HAL_UART_Receive_IT(&huart2, &rxByte, 1);
    }
}

void USBH_HID_EventCallback(USBH_HandleTypeDef *phost)
{
    HID_HandleTypeDef *hid;

    hid = (HID_HandleTypeDef *)
          phost->pActiveClass->pData;

    if (hid == NULL || hid->pData == NULL)
        return;

    uint32_t length =
        USBH_LL_GetLastXferSize(phost, hid->InPipe);

    if (length < 10)
        return;

    uint8_t *data = hid->pData;

    if (data[0] != 0x01)
        return;

    ps4LX = data[1];
    ps4LY = data[2];
    ps4RX = data[3];
    ps4RY = data[4];

    ps4LastReportTick = HAL_GetTick();
    ps4ReportCount++;
}

void PS4_UpdateLCD(void)
{
    uint32_t now = HAL_GetTick();

    // Update LCD every 100 ms
    if (now - lastLcdTick < 100)
        return;

    lastLcdTick = now;

    // Check PS4 communication
    uint8_t connected =
        (ps4ReportCount > 0 &&
         now - ps4LastReportTick < 500);

    if (connected != ps4Connected)
    {
        ps4Connected = connected;

        if (ps4Connected)
        {
            Nextion_SendCommand(
                "t1.txt=\"PS4 USB: CONNECTED\"");

            Nextion_SendCommand("t1.pco=2016");
        }
        else
        {
            Nextion_SendCommand(
                "t1.txt=\"USB: DISCONNECTED\"");

            Nextion_SendCommand("t1.pco=65504");
        }
    }

    if (!ps4Connected)
        return;

    if (ps4LX != lastLX)
    {
        lastLX = ps4LX;

        snprintf(lcdCmd, sizeof(lcdCmd),
                 "n1.val=%u", (unsigned)ps4LX);

        Nextion_SendCommand(lcdCmd);
    }

    if (ps4LY != lastLY)
    {
        lastLY = ps4LY;

        snprintf(lcdCmd, sizeof(lcdCmd),
                 "n2.val=%u", (unsigned)ps4LY);

        Nextion_SendCommand(lcdCmd);
    }

    if (ps4RX != lastRX)
    {
        lastRX = ps4RX;

        snprintf(lcdCmd, sizeof(lcdCmd),
                 "n3.val=%u", (unsigned)ps4RX);

        Nextion_SendCommand(lcdCmd);
    }

    if (ps4RY != lastRY)
    {
        lastRY = ps4RY;

        snprintf(lcdCmd, sizeof(lcdCmd),
                 "n4.val=%u", (unsigned)ps4RY);

        Nextion_SendCommand(lcdCmd);
    }
}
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
#ifdef USE_FULL_ASSERT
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
