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
#include "usb_device.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usbd_cdc_if.h"
#include "app.h"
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
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;

/* USER CODE BEGIN PV */

volatile int User_Mode_Flag=0;
volatile int TIM_Mode_Flag=0;
volatile int Mode_Change_Flag=0;
volatile int Wrong_Type_Flag=0xFF;

volatile static uint32_t usb_cnt=0;
uint8_t PWM_Message[4];
uint8_t Charater_Message;
volatile int Adjust_Flag=0;
volatile uint8_t Adjust_Message=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_TIM2_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_TIM3_Init(void);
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
  MX_DMA_Init();
  MX_USB_DEVICE_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim3);
  HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_4);
  servo_set_angle(90);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */ 
	    if(Adjust_Flag==1)
		{
			uint8_t b=Adjust_Message;
			Adjust_Flag=0;
			HAL_UART_Transmit(&huart1,&b,1,10);
			CDC_Transmit_FS(&b,1);
			servo_set_angle(b);
			
			//HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
		}
		if(Wrong_Type_Flag==0)
	    {
			static uint8_t mcf[]="frame_header_wrong\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Wrong_Type_Flag=0xFF;
		}
		
		if(Wrong_Type_Flag==1)
	    {
			static uint8_t mcf[]="CRC8_wrong\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Wrong_Type_Flag=0xFF;
		}
		if(Wrong_Type_Flag==2)
	    {
			static uint8_t mcf[]="len_wrong\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Wrong_Type_Flag=0xFF;
		}
		if(User_Mode_Flag==0&&Mode_Change_Flag==0)
	    {
			static uint8_t mcf[]="mode_change_to_1\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Mode_Change_Flag=1;
			
			HAL_UART_AbortReceive(&huart1);
			HAL_UART_Receive_IT(&huart1,PWM_Message,3);
		}
		if(User_Mode_Flag==1&&Mode_Change_Flag==0)
		{
			static uint8_t mcf[]="mode_change_to_2\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Mode_Change_Flag=1;
		}
		if(User_Mode_Flag==2&&Mode_Change_Flag==0)
		{
			static uint8_t mcf[]="mode_change_to_3\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Mode_Change_Flag=1;
			
			HAL_UART_AbortReceive(&huart1);
			HAL_UART_Receive_IT(&huart1,&Charater_Message,1);
		}
		if(User_Mode_Flag==3&&Mode_Change_Flag==0)
		{
			static uint8_t mcf[]="mode_change_to_4\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Mode_Change_Flag=1;
		}
		if(User_Mode_Flag==4&&Mode_Change_Flag==0)
		{
			static uint8_t mcf[]="mode_change_to_5\r\n";
			CDC_Transmit_FS(mcf,sizeof(mcf)-1);
			HAL_UART_Transmit(&huart1,mcf,sizeof(mcf)-1,100);
			Mode_Change_Flag=1;
		}
		if(User_Mode_Flag==0)
		{
			 
		}
		if(User_Mode_Flag==1)
		{
			
		}
		if(User_Mode_Flag==2)
		{
		if(Collact_Finish==1)
		{
			Best_Sellect();
			if(best_len==0)
			{
				uint8_t out[]="NONE\r\n";
				HAL_UART_Transmit(&huart1,out,6,100);
				Data_Collact_Reset();
				Collact_Finish=0;
			}
			else
			{
				best[best_len]='\r';
				best[best_len+1]='\n';
				best[best_len+2]='\0';
				HAL_UART_Transmit(&huart1,(uint8_t*)best,best_len+2,100);
				Data_Collact_Reset();
				Collact_Finish=0;
			}
			
				/*static char out[40];
				uint8_t n=0;
				uint8_t i;

				Collact_Finish=0;
				Best_Sellect();

				if(best_len==0)
				{
					out[n++]='N'; out[n++]='O'; out[n++]='N'; out[n++]='E';
				}
				else
				{
					for(i=0;i<best_len;i++) out[n++]=best[i];
				}

				out[n++]='\r';
				out[n++]='\n';
				out[n]='\0';

				HAL_UART_Transmit(&huart1,(uint8_t*)out,n,100);
				CDC_Transmit_FS((uint8_t*)out,n);*/

		}
		}
		if(User_Mode_Flag==3)
		{
			
		}
		if(User_Mode_Flag==4)
		{
			
		}

    /* USER CODE BEGIN 3 */
	  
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USB;
  PeriphClkInit.UsbClockSelection = RCC_USBCLKSOURCE_PLL_DIV1_5;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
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

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 72-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 20000-1;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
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
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 72-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 20000-1;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);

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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA1 PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PB0 */
  GPIO_InitStruct.Pin = GPIO_PIN_0;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI1_IRQn, 1, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI2_IRQn, 1, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3)
	{
		//usb_cnt++;
		//if(usb_cnt>=50)
		//{
		//usb_cnt=0;	
		//static uint8_t msg[]="hello usb\r\n";
        //CDC_Transmit_FS(msg,sizeof(msg)-1);
		//HAL_UART_Transmit(&huart1,msg,sizeof(msg)-1,100);
		//HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
		//}
		if(TIM_Mode_Flag==0&&HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9))
		{
			HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);	
			static uint8_t msg[]="hello usb\r\n";
			CDC_Transmit_FS(msg,sizeof(msg)-1);
			HAL_UART_Transmit(&huart1,msg,sizeof(msg)-1,100);
			TIM_Mode_Flag = 0xFF;
		}
		if(TIM_Mode_Flag==1&&HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1))
		{
			if(User_Mode_Flag!=4)
			{
				User_Mode_Flag++;
				Mode_Change_Flag=0;
				TIM_Mode_Flag = 0xFF;
			}
			else if(User_Mode_Flag==4)
			{
				User_Mode_Flag=0;
				Mode_Change_Flag=0;
				TIM_Mode_Flag = 0xFF;
			}
		}
		if(TIM_Mode_Flag==2&&HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2))
		{
			if(User_Mode_Flag!=0)
			{
				User_Mode_Flag--;
				Mode_Change_Flag=0;
				TIM_Mode_Flag = 0xFF;
			}
			else if(User_Mode_Flag==0)
			{
				User_Mode_Flag=4;
				Mode_Change_Flag=0;
				TIM_Mode_Flag = 0xFF;
			}
		}
		if(TIM_Mode_Flag==3)
		{
			TIM_Mode_Flag = 0xFF;
		}		
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
	{
		if(User_Mode_Flag==0)
		{
		HAL_UART_Receive_IT(&huart1,PWM_Message,3);
		proto_feed(PWM_Message);
		}
		if(User_Mode_Flag==2)
		{
			Data_Collact(Charater_Message);
			HAL_UART_Receive_IT(&huart1,&Charater_Message,1);
		}
	}
}	

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);

        HAL_UART_Receive_IT(&huart1,PWM_Message,3);
		
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_9)
	{
		TIM_Mode_Flag=0;
	}
	if(GPIO_Pin == GPIO_PIN_1)
	{		
		TIM_Mode_Flag=1;
	}
	if(GPIO_Pin == GPIO_PIN_2)
	{
		TIM_Mode_Flag=2;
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
