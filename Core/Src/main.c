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
#include <stdio.h>
#include"gpio_driver.h"
#include "uart_driver.h"
#include "timer_driver.h"
#include "rcc_driver.h"
#include"delay.h"
#include"adc_driver.h"
#include"spi_driver.h"
#include"uart_cli.h"
#include"math.h"
#include"systick.h"



/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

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
//	   int result = Add(10, 20);

//	   printf("Result = %d\n", result);
//
//	   return 0;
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
//  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Initialize leds */
//  BSP_LED_Init(LED2);

  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
//  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI);

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  GPIO_Output_Init(GPIOA,GPIO_PIN_5);
  GPIO_Input_Init(GPIOC,GPIO_PIN_13,MY_GPIO_PULLUP);
  GPIO_Interrupt_Init(GPIOC,GPIO_PIN_13,GPIO_FALLING_EDGE);
  UART_Handle_t huart2;
  huart2.Instance=USART2;
  huart2.Init.Baudrate=115200;
  huart2.Init.Mode=UART_MODE_TX_RX;
  huart2.Init.Parity=UART_PARITY_NONE;
  huart2.Init.Stopbits=UART_STOPBITS_1;
  huart2.Init.Wordlength=UART_WORDLENGTH_8B;
  huart2.Init.Oversampling=UART_OVERSAMPLING_16;
  SysTick_Init();

  UART_Init(&huart2);
  UART_RX_Interrupt_Init(&huart2);
  UART_TX_Interrupt_Init(&huart2);
//    send string 1 time
//  UART_SendString(&huart2,"Hello World My Name is E Sai Gagan\r\n",10);
////  receive char 1 time
//  char c=UART_ReceiveChar(&huart2);
//  UART_SendString(&huart2,"\r\nYou Typed: ");
//  UART_SendChar(&huart2,c);
//  Timer_Handle_t htim2;
////  Timer_Handle_t htim3;
////
////  htim3.Instance=TIM3;
////  htim3.Init.Prescaler=83;
////  htim3.Init.Period=999999;
////
////  Timer_Init(&htim3);
//
//
//
//  htim2.Instance=TIM2;
//////  htim2.Channel=TIM2_CHANNEL_1;
//  htim2.Init.Prescaler=8399;
//  htim2.Init.Period=9999;
////  htim2.Channel=TIMER_CHANNEL_1;
////  htim2.GPIOx=GPIOA;
////  htim2.Pin=GPIO_PIN_5;
////  htim2.AFno=1;
////
////  Timer_PWM_Init(&htim2);
////  Timer_PWM_SetDuty(&htim2,100);
////  Timer_PWM_Start(&htim2);
//
//  Timer_Init(&htim2);
//  Timer_EnableUpdateInterrupt(&htim2);
//  Timer_Start(&htim2);


//  ADC_Handle_t hadc1;
//  hadc1.Instance=ADC1;
//  hadc1.Conversion_no=1;
//  hadc1.Init.Conv1_Chno=ADC_CHANNEL_0;
//  hadc1.Init1.Conv1_SampleTime=ADC_SampleTime_480_CYCLES;
//  hadc1.Init2.Conv1_GPIOx=GPIOA;
//  hadc1.Init2.Conv1_Pin=0;
//  hadc1.Init.Conv2_Chno=ADC_CHANNEL_16;
//  hadc1.Init1.Conv2_SampleTime=ADC_SampleTime_480_CYCLES;
//  hadc1.Init2.Conv2_GPIOx=NULL;
//  hadc1.Init2.Conv2_Pin=0;
//  ADC_Init(&hadc1);
//  ADC_Start(&hadc1);
//  uint16_t adc_value[1];
//  ADC_Read(&hadc1,adc_value);
// uint8_t buffer[]={0x55, 0xAA, 0xA5};
////
//  SPI_Handle_t hspi1;
//  hspi1.Instance=SPI1;
//  hspi1.Init.Mode=SPI_MODE_MASTER;
//  hspi1.Init.CPHA=SPI_CPHA_LOW;
//  hspi1.Init.CPOL=SPI_CPOL_LOW;
//  hspi1.Init.BaudRatePrescaler=SPI_BR_DIV8;
//  hspi1.Init.BitOrder=SPI_LSBFIRST;
//  hspi1.Init.NSS=SPI_SOFTWARE_NSS;
//
//  SPI_Init(&hspi1);
//  SPI_Transmit(&hspi1,buffer,3);



uint8_t message[]="STM32F446RE";
  char received_data;

//  UART_SendString(&huart2,"You Typed:",1000);
//uint16_t bytes;
// UART_Transmit_IT(&huart2,message,sizeof(message),&bytes);
 uint16_t total_length=sizeof(message);
 uint16_t total_queued;
 uint16_t bytes_queued=0;
// UART_Transmit_IT(&huart2,message,total_length,&bytes_queued);
 total_queued=bytes_queued;
 void UART_MyTxBufferAvailableCallback(UART_Handle_t* huart){

		 uint16_t queued_now;
		 if(total_queued>=total_length){
			 huart2.TX_Buffer.uart_tx_all_data_queued=1;
			 return;
		 }
		 UART_Status status=UART_Transmit_IT(&huart2,&message[total_queued],total_length-total_queued,&queued_now);
		 total_queued=total_queued+queued_now;

		 if(status==UART_BUFFER_FULL){
			 return;
		 }

	 }
// volatile uint8_t tx_complete_count = 0;
void UART_My_TxCompletion(UART_Handle_t *huart){
//	UART_SendString(&huart2,"Transmission Complete",1000);
//	tx_complete_count++;
}


 UART_Register_Tx_BufferCallback(&huart2,UART_MyTxBufferAvailableCallback);
 UART_Tx_Complete_Callback(&huart2,UART_My_TxCompletion);

// UART_Transmit_IT(&huart2,"WORLD123");
  while (1)
  {
	  if(UART_GetTxBufferAvailability(&huart2)){
		  if(huart2.TxBufferAvailableCallback!=NULL){
		  			huart2.TxBufferAvailableCallback(&huart2);
		  		}
		  if ((!(huart2.Instance->CR1 & (1<<7)))&&(huart2.TX_Buffer.uart_tx_all_data_queued))
		         {
		             huart2.Instance->CR1 |=(1<<6);
		         }

	  }
	  if(UART_GetTxComplete(&huart2)){
		  if(huart2.TxCompleteCallback!=NULL){
			  huart2.TxCompleteCallback(&huart2);
		  }
	  }
	  if (UART_GetIdleStatus(&huart2))
	  {
//	      UART_SendString(&huart2, "\r\nIDLE DETECTED\r\n", 1000);
	  }
//	  if(UART_GetRxOverflowStatus(&huart2)){
//		  UART_SendString(&huart2,"OVERFLOW",1000);
//	  }
	  if(UART_GetReceivedChar(&huart2,&received_data)==UART_OK){
			  UART_SendChar(&huart2, received_data, 1000);
			  CLI_ProcessChar(received_data,&huart2);
		  }






//	  SPI_Transmit(&hspi1,buffer,3);
//	    UART_SendString(&huart2, "HELLO\r\n");
//
//	    for(volatile uint32_t i = 0; i < 500000; i++);
//	  ADC_Read(&hadc1, adc_value);
//
//	  char buffer[30];
//
//	  sprintf(buffer, "ADC Value: %u\r\n", adc_value[0]);
//
//	  UART_SendString(&huart2, buffer);
//
//	  HAL_Delay(500);
//	  UART_SendString(&huart2,"Hello World My Name is E Sai Gagan\r\n");
//	  GPIO_TogglePin(GPIOA,GPIO_PIN_5);
//	  HAL_Delay(100);
//  }

//	  for(uint32_t angle=0;angle<=180;angle++){
//		  	  Servo_SetAngle(&htim2,angle);
//		  	  Delay_ms(&htim3,10);
//
//	  }
//	  for(uint32_t angle=180;angle>0;angle--){
//		  Servo_SetAngle(&htim2,angle);
//		  Delay_ms(&htim3,10);
//	  }
//	  Servo_SetAngle(&htim2,0);
//	  HAL_Delay(1000);
//	  Servo_SetAngle(&htim2,90);
//	  HAL_Delay(1000);
//	  Servo_SetAngle(&htim2,180);
//	  HAL_Delay(1000);


//	  for(uint32_t d=0;d<=100;d++){
//		  Timer_PWM_SetDuty(&htim2,d);
//		  Delay_ms(&htim3,10);
//	  }
//	  for(uint32_t d=100;d>0;d--){
//		  Timer_PWM_SetDuty(&htim2,d);
//		  Delay_ms(&htim3,10);
//	  }
//	  Timer_PWM_SetDuty(&htim2,0);

//	  Delay_ms(&htim2,900);
//	  GPIO_TogglePin(GPIOA,GPIO_PIN_5);
//	  Receive Char many times
//	  char c=UART_ReceiveChar(&huart2);
//	  UART_SendString(&huart2,"\r\nYou Typed: ");
//	  UART_SendChar(&huart2,c);
//	  Receive String Many times
//	  char buffer[50];
//	  uint8_t i=0;
//	  while(1){
//		  char ch=UART_ReceiveChar(&huart2);
//		  if(ch=='\r' || ch=='\n'){
//		  	break;
//		  }
//		  buffer[i]=ch;
//		  i++;
//	  }
//	  buffer[i]='\0';
//	    UART_SendString(&huart2,"\r\nYou Typed: ");
//	    UART_SendString(&huart2,buffer);
//	    UART_SendString(&huart2,"\r\n");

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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pins : USART_TX_Pin USART_RX_Pin */
  GPIO_InitStruct.Pin = USART_TX_Pin|USART_RX_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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
