/*
 * libs_onewire_config.h
 *
 *  Created on: Mar 13, 2026
 *      Author: jorge
 */

#ifndef LIBS_INC_LIBS_ONEWIRE_CONFIG_H_
#define LIBS_INC_LIBS_ONEWIRE_CONFIG_H_

/*************************************************************************************************/
/** Includes **/
/*************************************************************************************************/

/* USER CODE BEGIN OW_INCLUDES */

/* USER CODE END OW_INCLUDES */

/*************************************************************************************************/
/** Configurations **/
/*************************************************************************************************/

/* USER CODE BEGIN OW_CONFIGURATION */

#define OW_MAX_DATA_LEN 16
#define OW_MAX_DEVICE   1 // estaba en 5 antes
#define OW_DUAL_PINS    0
#if (OW_DUAL_PINS == 1)
#define OW_INVERT_RX 0
#define OW_INVERT_TX 0
#endif

#define OW_TIM_RST         500
#define OW_TIM_RST_DET     100
#define OW_TIM_WRITE_HIGH  70
#define OW_TIM_WRITE_LOW   10
#define OW_TIM_READ_LOW    10
#define OW_TIM_READ_SAMPLE 10
#define OW_TIM_READ_HIGH   60

/* USER CODE END OW_CONFIGURATION */

#if (OW_MAX_DATA_LEN < 8)
#error OW_MAX_DATA_LEN should be bigger than 8!
#endif

#if ((OW_MAX_DEVICE <= 0) || (OW_MAX_DEVICE >= 255))
#error OW_MAX_DEVICE should be btween 1 and 255!
#endif

/*************************************************************************************************/
/** End of File **/
/*************************************************************************************************/

#endif /* LIBS_INC_LIBS_ONEWIRE_CONFIG_H_ */
