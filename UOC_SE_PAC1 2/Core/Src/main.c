/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  ******************************************************************************
  * UNIVERSITAT OBERTA DE CATALUNYA
  *
  * EMBEDDED SYSTEMS - PAC1
  *
  * SISTEMAS EMPOTRADOS - PAC1
  *
  * SISTEMES ENCASTATS - PAC1
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "memorymap.h"
#include "tim.h"
#include "gpio.h"

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

#define TEMPS_MAX 2000 //El mximo de tiempo entre parpadeos
#define TEMPS_MIN 125 //El tiempo mnimo entre parpadeos

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */

	//To analyze
	HAL_Init();

	/* Configure the system clock */
	SystemClock_Config();

	/* Initialize all configured peripherals - TO MODIFY */
	UOC_GPIO_Init();
	UOC_TIM6_Init();

	HAL_TIM_Base_Start_IT(&htim6);

	static uint32_t nombre_leds_actius = 1;
	GPIO_TypeDef* LED_GPIO_Port[] = {LED_0_GPIO_Port, LED_1_GPIO_Port, LED_2_GPIO_Port, LED_3_GPIO_Port, LED_4_GPIO_Port, LED_5_GPIO_Port};
	uint16_t LED_Pin[] = {LED_0_Pin, LED_1_Pin, LED_2_Pin, LED_3_Pin, LED_4_Pin, LED_5_Pin};
	static uint8_t estat_led = 0;
	static uint32_t interval_parpalleig = 1000; //1000 milisegons equivalen a 1 segon
	static uint32_t ultim_temps_de_parpalleig = 0;
	uint32_t temps_presionat_dreta = 0;
	uint32_t temps_presionat_esquerra = 0;

	/* Infinite loop */
	while (1)
	{
		if (HAL_GPIO_ReadPin(BUTTON_RIGHT_GPIO_Port, BUTTON_RIGHT_Pin)) {
			if (temps_presionat_dreta == 0) {
				//GUARDAMOS EL TIEMPO DE INICIO DE LA PULSACIN
				temps_presionat_dreta = HAL_GetTick();
			}
			//CUANDO PRESIONAMOS EL JOYSTICK A LA DERECHA CADA SEGUNDO ENCIENDAMOS UN LED MS
			if (HAL_GetTick() - temps_presionat_dreta >= 1000) {
				nombre_leds_actius++;
				if (nombre_leds_actius > 6) {
					nombre_leds_actius = 6;
				}
				temps_presionat_dreta = 0;
			}
		} else {
			//SI EL JOYSTICK NO HA SIDO PRESIONADO MNIMO 1 SEGUNDO, REINICIAMOS EL CONTADOR DE TIEMPO
			temps_presionat_dreta = 0;
		}

		if (HAL_GPIO_ReadPin(BUTTON_LEFT_GPIO_Port, BUTTON_LEFT_Pin)) {
			if (temps_presionat_esquerra == 0) {
				//GUARDAMOS EL TIEMPO DE INICIO DE LA PULSACIN
				temps_presionat_esquerra = HAL_GetTick();
			}
			//CUANDO PRESIONAMOS EL JOYSTICK A LA IZQUIERDO CADA SEGUNDO APAGAMOS UN LED MS
			if (HAL_GetTick() - temps_presionat_esquerra >= 1000) {
				nombre_leds_actius--;
				if (nombre_leds_actius < 1) {
					nombre_leds_actius = 1;
				}
				temps_presionat_esquerra = 0;
			}
		} else {
			temps_presionat_esquerra = 0;
		}

		//APAGAMOS EL RESTO DE LEDS
		for (int i = nombre_leds_actius; i < 6; i++) {
			HAL_GPIO_WritePin(LED_GPIO_Port[i], LED_Pin[i], GPIO_PIN_SET);
		}

		if (HAL_GPIO_ReadPin(BUTTON_UP_GPIO_Port, BUTTON_UP_Pin)) {
			//EN EL SIGUIENTE IF AUMENTAMOS LA FRECUENCIA POR DOS
			if (interval_parpalleig > TEMPS_MIN) {
				interval_parpalleig /= 2;
				HAL_Delay(1000);
			}
		} else if (HAL_GPIO_ReadPin(BUTTON_DOWN_GPIO_Port, BUTTON_DOWN_Pin)) {
			//EN EL SIGUIENTE IF REDUCIR LA FRECUENCIA POR DOS
			if (interval_parpalleig < TEMPS_MAX) {
				interval_parpalleig *= 2;
				HAL_Delay(1000);
			}
		}

		uint32_t current_time = HAL_GetTick(); //OBTENIM EL TEMPS ACTUAL
		if (current_time - ultim_temps_de_parpalleig >= interval_parpalleig) {
			//ALTERNAMOS EL ESTADO DE LOS LEDS
			estat_led = !estat_led;
			//EN EL SIGUIENTE FORO, SE ENCIENDEN O SE APAGUAN LOS LEDS DEPENDEN DE SU ESTADO
			for (int i = 0; i < nombre_leds_actius; i++) {
				if (estat_led) {
					HAL_GPIO_WritePin(LED_GPIO_Port[i],LED_Pin[i],GPIO_PIN_SET);
				} else {
					HAL_GPIO_WritePin(LED_GPIO_Port[i],LED_Pin[i],GPIO_PIN_RESET);
				}
			}
			//ACTUALIZAMOS EL TIEMPO DE PARPELEO
			ultim_temps_de_parpalleig = current_time;
		}
	}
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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE4) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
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
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/* Interrupt handling function */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	// Empty: logic is now in main loop
}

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
