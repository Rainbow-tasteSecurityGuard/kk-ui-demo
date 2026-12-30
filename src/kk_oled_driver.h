#pragma once
// ------------------------------------------------------------
// KK_OLED 硬件适配边界：nfc-carrier-v2 + ESP32 + SSD1306 128x64 I2C
//   - 控制器 SSD1306（128x64，页寻址）
//   - I2C 地址 0x3C（7 位），与 PCF8563T(0x51) 共用 Wire（SDA=21 / SCL=22）
//   - 无列/页偏移
//   - 只实现阻塞刷新；IT/DMA 返回 OLED_UNSUPPORTED
// ------------------------------------------------------------

#include "kk_oled.h"

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** 物理宽度 / 高度 / 页数 */
#define OLED_PHYSICAL_WIDTH   128U
#define OLED_PHYSICAL_HEIGHT  64U
#define OLED_PHYSICAL_PAGES   (OLED_PHYSICAL_HEIGHT / 8U)

OLED_Status OLED_DriverInit(void);
OLED_Status OLED_DriverWriteBlocking(void);
OLED_Status OLED_DriverWriteIT(void);
OLED_Status OLED_DriverWriteDMA(void);
bool        OLED_DriverIsBusy(void);
OLED_Status OLED_DriverSetContrast(uint8_t value);
OLED_Status OLED_DriverSetPowerSave(bool enable);
void        OLED_DriverHandleMemTxComplete(void);
void        OLED_DriverHandleError(void);

#ifdef __cplusplus
}
#endif
