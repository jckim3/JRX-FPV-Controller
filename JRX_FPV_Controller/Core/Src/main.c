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
#include "gamepad.h"
#include "nextion.h"
#include "rc_channels.h"
#include "rc_safety.h"
#include "rc_model.h"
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
volatile uint32_t buttonPressCount = 0;
volatile uint32_t buttonReleaseCount = 0;
// LED Control
uint32_t lastLedTick = 0;
uint8_t ledIndex = 0;

const uint16_t ledPins[4] = {
    GPIO_PIN_12,  // Green
    GPIO_PIN_13,  // Orange
    GPIO_PIN_14,  // Red
    GPIO_PIN_15   // Blue
};

// Touch Counter
uint32_t touchCount = 0;

// LCD Update Control
uint32_t lastLcdTick = 0;
uint8_t ps4Connected = 0;

// Previous Joystick Values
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
static void RC_Safety_UpdateLCD(void);
static void RC_Model_UpdateLCD(void);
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
  RC_Model_Init();
  Gamepad_Init();
  Nextion_Init(&huart2);
  RC_Init();
  RC_Safety_Init();


  HAL_Delay(1000);

  // Initialize Nextion display
  Nextion_SendCommand("dim=100");
  Nextion_SendCommand("page 0");
  Nextion_SendCommand("n0.val=0");


  /* USER CODE END 2 */

  /* Infinite loop */

  /* USER CODE BEGIN WHILE */
  while (1)
  {
      /* USER CODE END WHILE */

      MX_USB_HOST_Process();

      /* USER CODE BEGIN 3 */
      Gamepad_Update();
      if (Gamepad_JustPressed(PS4_TRIANGLE))
      {
          buttonPressCount++;
      }

      if (Gamepad_JustReleased(PS4_TRIANGLE))
      {
          buttonReleaseCount++;
      }
      RC_Safety_Update();
      RC_Model_Update();
      RC_Update();
      PS4_UpdateLCD();
      RC_Safety_UpdateLCD();
      RC_Model_UpdateLCD();

      // Process Nextion Touch Event
      NextionTouchEvent_t event;

      if (Nextion_GetTouchEvent(&event))
      {
          if (event.PageID == 0 && event.Event == 0)
          {
              switch (event.ComponentID)
              {
                  case 4:  // COUNT UP
                      touchCount++;
                      Nextion_SetNumber("n0", touchCount);
                      break;

                  case 5:  // RESET
                      touchCount = 0;
                      Nextion_SetNumber("n0", touchCount);
                      break;

                  default:
                      break;
              }
          }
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
void PS4_UpdateLCD(void)
{
    uint32_t now = HAL_GetTick();

    // Update LCD every 100 ms
    if (now - lastLcdTick < 100)
        return;

    lastLcdTick = now;

    // Check PS4 communication
    uint8_t connected = Gamepad_IsConnected();

    if (connected != ps4Connected)
    {
        ps4Connected = connected;

        if (ps4Connected)
        {
            Nextion_SetText("t1", "PS4 USB: CONNECTED");
            Nextion_SetColor("t1", 2016);
        }
        else
        {
            Nextion_SetText("t1", "USB: DISCONNECTED");
            Nextion_SetColor("t1", 65504);
        }
    }

    if (!ps4Connected)
        return;

    // Left Stick X
    if (gamepad.LX != lastLX)
    {
        lastLX = gamepad.LX;
        Nextion_SetNumber("n1", gamepad.LX);
    }

    // Left Stick Y
    if (gamepad.LY != lastLY)
    {
        lastLY = gamepad.LY;
        Nextion_SetNumber("n2", gamepad.LY);
    }

    // Right Stick X
    if (gamepad.RX != lastRX)
    {
        lastRX = gamepad.RX;
        Nextion_SetNumber("n3", gamepad.RX);
    }

    // Right Stick Y
    if (gamepad.RY != lastRY)
    {
        lastRY = gamepad.RY;
        Nextion_SetNumber("n4", gamepad.RY);
    }
}

static void RC_Safety_UpdateLCD(void)
{
    static int32_t lastState = -1;

    if (lastState == (int32_t)rcSafetyState)
        return;

    switch (rcSafetyState)
    {
        case RC_DISARMED:

            Nextion_SetText("tArm", "DISARMED");
            Nextion_SetColor("tArm", 63488);
            break;

        case RC_ARM_PENDING:

            Nextion_SetText("tArm", "ARM PENDING");
            Nextion_SetColor("tArm", 65504);
            break;

        case RC_ARM_REQUESTED:

            Nextion_SetText("tArm", "ARM REQUESTED");
            Nextion_SetColor("tArm", 2016);
            break;

        default:
            return;
    }

    lastState = (int32_t)rcSafetyState;
}

static void RC_Model_UpdateLCD(void)
{
    static int32_t lastModel = -1;

    RC_ModelType_t model = RC_Model_GetType();

    if (lastModel == (int32_t)model)
        return;

    char text[40];

    snprintf(text, sizeof(text),
             "MODEL: %s", RC_Model_GetName());

    Nextion_SetText("tModel", text);

    lastModel = (int32_t)model;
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
