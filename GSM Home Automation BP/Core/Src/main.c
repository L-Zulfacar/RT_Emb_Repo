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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include <ctype.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PIN_CODE "1234"
// Whitelist: change to your numbers
const char *allowed_numbers[] = {
  "+201001451300",
  "+201147963004"
};
#define NUMBER_COUNT (sizeof(allowed_numbers) / sizeof(allowed_numbers[0]))
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
char tx_data[90];
uint8_t led1_state = 0, led2_state = 0, led3_state = 0, led4_state = 0;
char rx_line[200];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */
void ControlLED(uint8_t command);
void SendLEDStates(const char *number);
void SendAT(const char *cmd);
uint8_t ReadLine(char *buf, uint16_t size);
const char *FindSender(const char *header);
void ProcessSMS(char *text, const char *sender);   // Person 2 writes this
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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(10000);                  // wait for the network
  SendAT("AT\r\n");
  SendAT("AT\r\n");
  SendAT("ATE0\r\n");                // echo off
  SendAT("AT+CMGF=1\r\n");           // SMS text mode
  SendAT("AT+CNMI=2,2,0,0,0\r\n");   // forward new SMS to the STM32
  __HAL_UART_CLEAR_OREFLAG(&huart2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
while (1)
{
	    /* USER CODE END WHILE */

	    /* USER CODE BEGIN 3 */
	    if (ReadLine(rx_line, sizeof(rx_line)) && strncmp(rx_line, "+CMT:", 5) == 0)
	    {
	      const char *sender = FindSender(rx_line);

	      if (ReadLine(rx_line, sizeof(rx_line)) && sender != NULL)
	      {
	        ProcessSMS(rx_line, sender);
	      }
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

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
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9, GPIO_PIN_RESET);

  /*Configure GPIO pins : PB6 PB7 PB8 PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void SendAT(const char *cmd)
{
  HAL_UART_Transmit(&huart2, (uint8_t*)cmd, strlen(cmd), HAL_MAX_DELAY);
  HAL_Delay(1000);
}

// Reads one line from the SIM800L. Returns 1 if a full line arrived.
uint8_t ReadLine(char *buf, uint16_t size)
{
  uint16_t i = 0;
  uint8_t c;

  while (HAL_UART_Receive(&huart2, &c, 1, 30000) == HAL_OK)
  {
    if (c == '\r' || c == '\n')
    {
      if (i > 0)
      {
        buf[i] = '\0';
        return 1;
      }
    }
    else if (i < size - 1)
    {
      buf[i++] = c;
    }
  }
  return 0;
}

// Returns the sender's number if it is allowed, otherwise NULL
const char *FindSender(const char *header)
{
  char quoted[24];

  for (uint8_t n = 0; n < NUMBER_COUNT; n++)
  {
    snprintf(quoted, sizeof(quoted), "+CMT: \"%s\"", allowed_numbers[n]);
    if (strncmp(header, quoted, strlen(quoted)) == 0)
    {
      return allowed_numbers[n];
    }
  }
  return NULL;
}
void ProcessSMS(char *text, const char *sender)
{
  // {ON, OFF} characters for LED1 to LED4
  const char codes[4][2] = { {'9','2'}, {'3','4'}, {'5','6'}, {'7','8'} };
  char expected[24];

  // Make capitals and remove spaces at the end
  for (char *p = text; *p; p++) *p = toupper((unsigned char)*p);
  size_t len = strlen(text);
  while (len > 0 && text[len - 1] == ' ') text[--len] = '\0';

  snprintf(expected, sizeof(expected), "%s STATUS", PIN_CODE);
  if (strcmp(text, expected) == 0)
  {
    SendLEDStates(sender);
    return;
  }

  for (uint8_t led = 0; led < 4; led++)
  {
    for (uint8_t off = 0; off < 2; off++)
    {
      snprintf(expected, sizeof(expected), "%s LED%d %s",
               PIN_CODE, led + 1, off ? "OFF" : "ON");
      if (strcmp(text, expected) == 0)
      {
        ControlLED(codes[led][off]);
        SendLEDStates(sender);
        return;
      }
    }
  }
}

void ControlLED(uint8_t command)
{
  if (command == '9') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET);   led1_state = 1; }
  if (command == '2') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET); led1_state = 0; }
  if (command == '3') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);   led2_state = 1; }
  if (command == '4') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET); led2_state = 0; }
  if (command == '5') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);   led3_state = 1; }
  if (command == '6') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET); led3_state = 0; }
  if (command == '7') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);   led4_state = 1; }
  if (command == '8') { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET); led4_state = 0; }
}

void SendLEDStates(const char *number)
{
  uint8_t end = 0x1A;   // Ctrl+Z means "send"

  snprintf(tx_data, sizeof(tx_data), "AT+CMGS=\"%s\"\r", number);
  SendAT(tx_data);      // start an SMS to this number

  snprintf(tx_data, sizeof(tx_data), "LED1:%s LED2:%s LED3:%s LED4:%s",
           led1_state ? "ON" : "OFF", led2_state ? "ON" : "OFF",
           led3_state ? "ON" : "OFF", led4_state ? "ON" : "OFF");
  HAL_UART_Transmit(&huart2, (uint8_t*)tx_data, strlen(tx_data), HAL_MAX_DELAY);
  HAL_UART_Transmit(&huart2, &end, 1, HAL_MAX_DELAY);

  HAL_Delay(5000);      // wait while it sends
  __HAL_UART_CLEAR_OREFLAG(&huart2);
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
