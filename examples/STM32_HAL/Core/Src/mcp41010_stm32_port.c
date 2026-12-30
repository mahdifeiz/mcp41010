/**
 * @file    mcp41010_stm32_port.c
 * @brief   لایه انتقال MCP41010 با STM32Cube HAL (بدون وابستگی به مدل STM32)
 *
 * فقط از سه تابع HAL استفاده می‌شود که در همه خانواده‌های STM32 وجود دارند:
 *   - HAL_GPIO_WritePin
 *   - HAL_GPIO_Init
 *   - HAL_SPI_TransmitReceive
 * چون MCP41010 فقط داده می‌گیرد (SO ندارد)، بایت دریافتی مهم نیست.
 */

#include "mcp41010_stm32_port.h"

/* ------------------------------------------------------------------------- */
/* راه‌اندازی پایه CS                                                        */
/* ------------------------------------------------------------------------- */
void mcp41010_stm32_init(void)
{
    GPIO_InitTypeDef init;

    /* 1) CS را در سطح 1 قرار می‌دهیم تا چیپ انتخاب نشود */
    HAL_GPIO_WritePin(MCP41010_CS_PORT, MCP41010_CS_PIN, GPIO_PIN_SET);

    /* 2) CS را خروجی push-pull بدون pull-up/pull-down تنظیم می‌کنیم */
    init.Pin   = MCP41010_CS_PIN;
    init.Mode  = GPIO_MODE_OUTPUT_PP;
    init.Pull  = GPIO_NOPULL;
    init.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(MCP41010_CS_PORT, &init);
}

/* ------------------------------------------------------------------------- */
/* کنترل پایه CS                                                             */
/* ------------------------------------------------------------------------- */
void mcp41010_stm32_cs(uint8_t level)
{
    /* سطح 0 = فعال، سطح 1 = غیرفعال */
    HAL_GPIO_WritePin(MCP41010_CS_PORT, MCP41010_CS_PIN,
                      (level != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/* ------------------------------------------------------------------------- */
/* ارسال و دریافت یک بایت با SPI                                             */
/* ------------------------------------------------------------------------- */
uint8_t mcp41010_stm32_xfer(uint8_t tx)
{
    uint8_t rx = 0U;

    /* یک بایت می‌فرستیم و هم‌زمان یک بایت می‌گیریم (در حالت Master ساعت تولید می‌شود) */
    (void)HAL_SPI_TransmitReceive(MCP41010_SPI_HANDLE, &tx, &rx, 1U,
                                  MCP41010_SPI_TIMEOUT);

    return rx;
}
