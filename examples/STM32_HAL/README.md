# مثال MCP41010 برای همه میکروکنترلرهای STM32 (CubeMX + HAL)

این مثال به مدل میکرو وابسته نیست. با STM32Cube HAL نوشته شده و روی هر
میکروی STM32 (F0، F1، F3، F4، F7، G0، G4، H7، L0، L1، L4، U5 و ...) کار می‌کند.
کتابخانه `src/mcp41010.c` هم مستقل از میکرو است.

## فایل‌ها

| مسیر | توضیح |
|------|-------|
| `Core/Inc/mcp41010_stm32_port.h` | تنظیمات کاربر: هندل SPI، پایه CS، زمان انتظار |
| `Core/Src/mcp41010_stm32_port.c` | پیاده‌سازی CS و تبادل بایت با توابع HAL |
| `Core/Src/mcp41010_example.c` | مثال: تغییر آرام وایپر 0 تا 255 و برعکس |

## مراحل استفاده در پروژه CubeMX (برای هر STM32)

1. در CubeMX پروژه جدید برای میکروی خودتان بسازید.
2. در بخش Connectivity یک SPI را فعال کنید:
   - Mode: **Full-Duplex Master**
   - Data Size: **8 Bits**
   - First Bit: **MSB First**
   - Clock Polarity: **Low**، Clock Phase: **1 Edge** (حالت 0)
   - سرعت SPI: حدود 1 تا 2 مگاهرتز (مثلاً Prescaler = 16 یا 32)
3. یک پایه GPIO را به عنوان **GPIO_Output** برای CS انتخاب کنید.
4. در Project Manager، ابزار **MDK-ARM (Keil)** را انتخاب و پروژه را بسازید.
5. این فایل‌ها را به پروژه Keil اضافه کنید:
   - `src/mcp41010.h` و `src/mcp41010.c`
   - `examples/STM32_HAL/Core/Inc/mcp41010_stm32_port.h`
   - `examples/STM32_HAL/Core/Src/mcp41010_stm32_port.c`
   - `examples/STM32_HAL/Core/Src/mcp41010_example.c`
6. در `mcp41010_stm32_port.h` فقط این چهار مقدار را با پایه‌ها و SPI خودتان تنظیم کنید:

```c
extern SPI_HandleTypeDef hspi1;
#define MCP41010_SPI_HANDLE     (&hspi1)      /* هندل SPI از CubeMX */

#define MCP41010_CS_PORT        GPIOA         /* پورت پایه CS */
#define MCP41010_CS_PIN         GPIO_PIN_4    /* شماره پایه CS */

#define MCP41010_SPI_TIMEOUT    10U           /* میلی‌ثانیه */
```

7. در `main.c` پروژه CubeMX، بعد از `MX_SPIx_Init()` این خط را بگذارید و در حلقه `while (1)` تابع گام مثال را صدا بزنید:

```c
/* بعد از راه‌اندازی SPI */
mcp41010_example_init();

while (1)
{
    mcp41010_example_step();   /* تغییر آرام وایپر 0 تا 255 و برعکس */
}
```

8. کلید **F7** را در Keil بزنید. همچنین می‌توانید مستقیم از API کتابخانه استفاده کنید (`mcp41010_write_value`، `mcp41010_write_percent`، `mcp41010_shutdown` و ...).

## نکته‌ها

- اتصال SPI را در CubeMX در حالت **Full-Duplex** بگذارید (نه Receive Only).
- کتابخانه پایه CS را در سطح 0 فعال می‌کند؛ پس در CubeMX برای CS گزینه **GPIO output level = High** را انتخاب کنید.
- برای چند چیپ روی یک SPI، برای هر چیپ یک ساختار `mcp41010_t` بسازید و تابع CS جداگانه بدهید.
