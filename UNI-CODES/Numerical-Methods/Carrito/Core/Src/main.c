/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * IKGB 
  * @file           : main.c
  * @brief          : Seguidor de Linea Difuso - Pista Negra, Linea Blanca
  * v14: ADC MANUAL (polling) en lugar de DMA - lazo de control no bloqueado.
  *      ADC lee CH0 (PA0) y CH1 (PA1) secuencialmente en cada iteracion.
  *
  *   Pines: PA0/PA1 = sensores ADC. PA5 = TIM2_CH1 (izq). PB3 = TIM2_CH2 (der).
  *          PA9/PA10 = USART1 TX/RX (telemetria al ESP).
  *   Timer: Prescaler=99, Period=99 -> 10 kHz. Duty 0..99 directo.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define ADC_BLANCO_VAL  3000U   // ADC bajo  -> blanco (linea) -> 100% blancura
#define ADC_NEGRO_VAL   4000U   // ADC alto  -> negro (fondo)  -> 0% blancura

#define VEL_FRENO       1.9f
#define VEL_LENTO       12.7f
#define VEL_RAPIDO      20.0f

#define PWM_DEFAULT     10
#define PWM_MIN         5
#define PWM_MAX         100

#define TELEMETRIA_CADA 50      // transmitir cada N vueltas (throttle)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

// Lecturas crudas del ADC: [0]=Sensor Izq (PA0), [1]=Sensor Der (PA1)
uint16_t variables_adc[2] = {0, 0};

// Porcentaje de "Blancura" (0% negro, 100% blanco)
float x_izq = 0.0f;
float x_der = 0.0f;

// Pertenencias - Sensor Izquierdo
float izq_blanco = 0.0f, izq_gris = 0.0f, izq_negro = 0.0f;
// Pertenencias - Sensor Derecho
float der_blanco = 0.0f, der_gris = 0.0f, der_negro = 0.0f;

// Duty de los motores (0..99)
volatile uint8_t pwm_izq = PWM_DEFAULT;
volatile uint8_t pwm_der = PWM_DEFAULT;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM2_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
static float obtener_minimo(float a, float b) { return (a < b) ? a : b; }
static float obtener_maximo(float a, float b) { return (a > b) ? a : b; }
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  // Habilitar FPU manualmente (CP10 y CP11 a acceso completo).
  SCB->CPACR |= ((3UL << 20) | (3UL << 22));
  __DSB();
  __ISB();
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */
  // Arrancar PWM (CH1 = PA5 izq, CH2 = PB3 der)
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    static uint32_t tx_cnt = 0;

    // -------------------------------------------------------------------------
    // PASO 0: LECTURA MANUAL ADC (CH0 -> izq, CH1 -> der)
    HAL_ADC_Start(&hadc1);

    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
        variables_adc[0] = HAL_ADC_GetValue(&hadc1);   // CH0 - sensor izquierdo

    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
        variables_adc[1] = HAL_ADC_GetValue(&hadc1);   // CH1 - sensor derecho

    HAL_ADC_Stop(&hadc1);

    // -------------------------------------------------------------------------
    // PASO 1: NORMALIZACION
    //   Negro (fondo)        -> ADC alto ~4000 -> 0% blancura
    //   Blanco (linea pista) -> ADC bajo ~3000 -> 100% blancura
    // -------------------------------------------------------------------------
    const float rango = (float)(ADC_NEGRO_VAL - ADC_BLANCO_VAL);  // 1000

    uint16_t raw_izq = variables_adc[0];
    uint16_t raw_der = variables_adc[1];

    if (raw_izq < ADC_BLANCO_VAL) raw_izq = ADC_BLANCO_VAL;
    if (raw_izq > ADC_NEGRO_VAL)  raw_izq = ADC_NEGRO_VAL;
    if (raw_der < ADC_BLANCO_VAL) raw_der = ADC_BLANCO_VAL;
    if (raw_der > ADC_NEGRO_VAL)  raw_der = ADC_NEGRO_VAL;

    x_izq = ((float)(ADC_NEGRO_VAL - raw_izq) / rango) * 100.0f;
    x_der = ((float)(ADC_NEGRO_VAL - raw_der) / rango) * 100.0f;

    // -------------------------------------------------------------------------
    // PASO 2: FUZZIFICACION (negro+gris+blanco suman 1)
    //   NEGRO : 1 hasta x=25, baja a 0 en x=50
    //   GRIS  : triangulo pico en 50 (sube 25->50, baja 50->75)
    //   BLANCO: sube 50->75, 1 desde x=75
    // -------------------------------------------------------------------------
    // IZQUIERDO
    if      (x_izq <= 25.0f) izq_negro = 1.0f;
    else if (x_izq <  50.0f) izq_negro = (50.0f - x_izq) / 25.0f;
    else                     izq_negro = 0.0f;

    if      (x_izq > 25.0f && x_izq <= 50.0f) izq_gris = (x_izq - 25.0f) / 25.0f;
    else if (x_izq > 50.0f && x_izq <  75.0f) izq_gris = (75.0f - x_izq) / 25.0f;
    else                                       izq_gris = 0.0f;

    if      (x_izq >= 75.0f) izq_blanco = 1.0f;
    else if (x_izq >  50.0f) izq_blanco = (x_izq - 50.0f) / 25.0f;
    else                     izq_blanco = 0.0f;

    // DERECHO
    if      (x_der <= 25.0f) der_negro = 1.0f;
    else if (x_der <  50.0f) der_negro = (50.0f - x_der) / 25.0f;
    else                     der_negro = 0.0f;

    if      (x_der > 25.0f && x_der <= 50.0f) der_gris = (x_der - 25.0f) / 25.0f;
    else if (x_der > 50.0f && x_der <  75.0f) der_gris = (75.0f - x_der) / 25.0f;
    else                                       der_gris = 0.0f;

    if      (x_der >= 75.0f) der_blanco = 1.0f;
    else if (x_der >  50.0f) der_blanco = (x_der - 50.0f) / 25.0f;
    else                     der_blanco = 0.0f;

    // -------------------------------------------------------------------------
    // PASO 3: MOTOR DE INFERENCIA (5 reglas)
    // -------------------------------------------------------------------------
    float R1_centrado   = obtener_minimo(izq_blanco, der_blanco);  // ambos blanco
    float R2_va_der     = obtener_minimo(izq_blanco, der_negro);   // izq blanco, der negro
    float R4_va_izq     = obtener_minimo(izq_negro,  der_blanco);  // izq negro, der blanco
    float R3_perdido    = obtener_minimo(izq_negro,  der_negro);   // ambos negro
    float R5_precaucion = obtener_maximo(izq_gris,   der_gris);    // alguno gris

    // -------------------------------------------------------------------------
    // PASO 4: DEFUZZIFICACION (singletons / promedio ponderado)
    // -------------------------------------------------------------------------
    // Izq: R1->rapido, R2->rapido, R4->freno, R3->lento, R5->lento
    float numerador_izq = (R1_centrado   * VEL_LENTO) +
                          (R2_va_der     * VEL_RAPIDO) +
                          (R4_va_izq     * VEL_FRENO)  +
                          (R3_perdido    * VEL_LENTO)  +
                          (R5_precaucion * VEL_LENTO);

    // Der: R1->rapido, R2->freno, R4->rapido, R3->lento, R5->lento
    float numerador_der = (R1_centrado   * VEL_LENTO) +
                          (R2_va_der     * VEL_FRENO)  +
                          (R4_va_izq     * VEL_RAPIDO ) +
                          (R3_perdido    * VEL_LENTO)  +
                          (R5_precaucion * VEL_LENTO);

    float denominador = R1_centrado + R2_va_der + R4_va_izq + R3_perdido + R5_precaucion;

    pwm_izq = PWM_DEFAULT;
    pwm_der = PWM_DEFAULT;

    if (denominador > 0.01f) {
        float out_izq = numerador_izq / denominador;
        float out_der = numerador_der / denominador;

        if (out_izq > (float)PWM_MAX) out_izq = (float)PWM_MAX;
        if (out_der > (float)PWM_MAX) out_der = (float)PWM_MAX;

        // Piso de arranque, pero respeta el freno real (puede quedar en 0)
        if (out_izq > VEL_FRENO && out_izq < (float)PWM_MIN) out_izq = (float)PWM_MIN;
        if (out_der > VEL_FRENO && out_der < (float)PWM_MIN) out_der = (float)PWM_MIN;

        if (out_izq < 0.0f) out_izq = 0.0f;
        if (out_der < 0.0f) out_der = 0.0f;

        pwm_izq = (uint8_t)out_izq;
        pwm_der = (uint8_t)out_der;
    }

    // -------------------------------------------------------------------------
    // PASO 5: SALIDA FISICA PWM
    // -------------------------------------------------------------------------
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pwm_izq);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pwm_der* 1.2);

    // -------------------------------------------------------------------------
    // PASO 6: TELEMETRIA NO BLOQUEANTE
    // -------------------------------------------------------------------------
    if (++tx_cnt >= TELEMETRIA_CADA) {
        tx_cnt = 0;
        if (huart1.gState == HAL_UART_STATE_READY) {
            static char tx_buf[48];
            int n = snprintf(tx_buf, sizeof(tx_buf),
                "IZQ=%u,DER=%u,PIZQ=%u,PDER=%u\n",
                (unsigned)variables_adc[0],
                (unsigned)variables_adc[1],
                (unsigned)pwm_izq,
                (unsigned)pwm_der);
            HAL_UART_Transmit_IT(&huart1, (uint8_t*)tx_buf, (uint16_t)n);
        }
    }
  }
  /* USER CODE END WHILE */

  /* USER CODE BEGIN 3 */

  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void){
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 100;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  *   - ScanConvMode ENABLE: convierte CH0 y CH1 en secuencia.
  *   - ContinuousConvMode DISABLE: una secuencia por Start (polling manual).
  *   - DMAContinuousRequests DISABLE: sin DMA.
  *   - SamplingTime 84CYCLES: garantiza que CH1 complete su conversion
  *     antes de que PollForConversion agote el timeout (antes: 3CYCLES
  *     era insuficiente y CH1 siempre devolvía 0).
  * @retval None
  */
static void MX_ADC1_Init(void){
  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler        = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution            = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode          = ENABLE;
  hadc1.Init.ContinuousConvMode    = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge  = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv      = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign             = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion       = 2;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection          = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  // Canal 0 - Sensor Izquierdo (PA0)
  // CORRECCION: 84CYCLES en lugar de 3CYCLES
  sConfig.Channel      = ADC_CHANNEL_0;
  sConfig.Rank         = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_84CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  // Canal 1 - Sensor Derecho (PA1)
  // CORRECCION: SamplingTime especificado explicitamente (antes se omitia,
  // heredando un valor indeterminado de la struct).
  sConfig.Channel      = ADC_CHANNEL_1;
  sConfig.Rank         = 2;
  sConfig.SamplingTime = ADC_SAMPLETIME_84CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */
}

/**
  * @brief TIM2 Initialization Function
  * @retval None
  */
static void MX_TIM2_Init(void){
  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig     = {0};
  TIM_OC_InitTypeDef sConfigOC              = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */

  htim2.Instance               = TIM2;
  htim2.Init.Prescaler         = 99;
  htim2.Init.CounterMode       = TIM_COUNTERMODE_UP;
  htim2.Init.Period            = 99;
  htim2.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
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
  sMasterConfig.MasterSlaveMode     = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }

  sConfigOC.OCMode     = TIM_OCMODE_PWM1;
  sConfigOC.Pulse      = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

  HAL_TIM_MspPostInit(&htim2);
}

/**
  * @brief USART1 Initialization Function
  * @retval None
  */
static void MX_USART1_UART_Init(void){
  huart1.Instance          = USART1;
  huart1.Init.BaudRate     = 9600;
  huart1.Init.WordLength   = UART_WORDLENGTH_8B;
  huart1.Init.StopBits     = UART_STOPBITS_1;
  huart1.Init.Parity       = UART_PARITY_NONE;
  huart1.Init.Mode         = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @retval None
  */
static void MX_GPIO_Init(void){
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void){
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif /* USE_FULL_ASSERT */