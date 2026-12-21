#if defined(STM32F1) || defined(STM32F2) || defined(STM32F3) || defined(STM32F4)
#include "comm_can_stm32_bxCAN.hpp"

CAN_HandleTypeDef hcan1;

extern "C" void HAL_CAN_MspInit(CAN_HandleTypeDef *canHandle)
{
    if (canHandle->Instance == CAN1)
    {
        GPIO_InitTypeDef GPIO_InitStruct = {};

        __HAL_RCC_CAN1_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();

        GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
        GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;

        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
}
#endif