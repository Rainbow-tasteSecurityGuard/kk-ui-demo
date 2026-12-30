// ------------------------------------------------------------
// KK_OLED 硬件适配：ESP32 + SSD1306 128x64 + I2C(0x3C)
//   总线由工程 setup() 预先 Wire.begin(21, 22)（OLED 与 RTC 共用）
//   本驱动只用阻塞 I2C 传输；IT/DMA 明确返回 OLED_UNSUPPORTED
// ------------------------------------------------------------
#include "kk_oled_driver.h"
extern "C" {
#include "kk_oled_internal.h"
}

#include <Arduino.h>
#include <Wire.h>

extern "C" {

// SSD1306 I2C 控制字节
#define OLED_CTRL_CMD   0x00U
#define OLED_CTRL_DATA  0x40U

// 与工程引脚/地址一致：SSD1306 7 位地址 0x3C，SDA=21，SCL=22
#define OLED_I2C_ADDR   0x3CU
#define OLED_I2C_SDA    21
#define OLED_I2C_SCL    22
#define OLED_I2C_FREQ   400000U

// 单次 I2C 传输的最大数据字节数（Wire 默认缓冲 128B，留 1B 给控制字节）
#define OLED_CHUNK      120U

static bool s_busy = false;
static bool s_power_save = false;

/** 通过控制字节 0x00 阻塞发送一组 SSD1306 命令。 */
static bool oled_send_cmd(const uint8_t *cmd, uint16_t len)
{
    Wire.beginTransmission(OLED_I2C_ADDR);
    Wire.write(OLED_CTRL_CMD);
    for (uint16_t i = 0; i < len; ++i) {
        Wire.write(cmd[i]);
    }
    return Wire.endTransmission() == 0;
}

/** 通过控制字节 0x40 分块阻塞发送显存数据。 */
static bool oled_send_data(const uint8_t *data, uint16_t len)
{
    while (len > 0U) {
        uint16_t chunk = (len > OLED_CHUNK) ? OLED_CHUNK : len;
        Wire.beginTransmission(OLED_I2C_ADDR);
        Wire.write(OLED_CTRL_DATA);
        for (uint16_t i = 0; i < chunk; ++i) {
            Wire.write(data[i]);
        }
        if (Wire.endTransmission() != 0) {
            return false;
        }
        data += chunk;
        len -= chunk;
    }
    return true;
}

/** 初始化 SSD1306：清空显存后再点亮显示。 */
OLED_Status OLED_DriverInit(void)
{
    // 已验证的 SSD1306 128x64 初始化序列（显示关闭状态开始）
    static const uint8_t init_cmds[] = {
        0xAE,             // display off
        0xD5, 0x80,       // clock divide ratio / oscillator frequency
        0xA8, 0x3F,       // multiplex ratio 64
        0xD3, 0x00,       // display offset 0
        0x40,             // display start line 0
        0x8D, 0x14,       // charge pump enable
        0x20, 0x00,       // horizontal addressing mode
        0xA1,             // segment remap (column 127 -> SEG0)
        0xC8,             // COM scan direction remapped
        0xDA, 0x12,       // COM pins hardware config
        0x81, 0xCF,       // contrast
        0xD9, 0xF1,       // pre-charge period
        0xDB, 0x40,       // VCOMH deselect level
        0x2E,             // deactivate scroll
        0xA4,             // output RAM to display
        0xA6              // normal display (not inverted)
    };
    static const uint8_t zeros[OLED_PHYSICAL_WIDTH] = {0};
    uint8_t page;

    if (s_busy) {
        return OLED_BUSY;
    }
    s_busy = true;
    s_power_save = false;

    // 确认总线在正确的引脚和速率上（Wire 已由 setup 初始化，这里只设置参数）
    Wire.setClock(OLED_I2C_FREQ);
    Wire.setTimeOut(50);

    delay(20);
    if (!oled_send_cmd(init_cmds, sizeof(init_cmds))) {
        s_busy = false;
        return OLED_ERROR;
    }
    // 逐页清空显存：设置页号 + 列地址（低/高），再写 128 个 0
    for (page = 0U; page < OLED_PHYSICAL_PAGES; ++page) {
        uint8_t cmd[3] = {
            (uint8_t)(0xB0U | page), // page start address
            0x00U,                   // column low nibble
            0x10U                    // column high nibble
        };
        if (!oled_send_cmd(cmd, sizeof(cmd)) ||
            !oled_send_data(zeros, sizeof(zeros))) {
            s_busy = false;
            return OLED_ERROR;
        }
    }
    {
        const uint8_t display_on = 0xAFU;
        if (!oled_send_cmd(&display_on, 1U)) {
            s_busy = false;
            return OLED_ERROR;
        }
    }
    s_busy = false;
    return OLED_OK;
}

/** 按页阻塞发送核心生成的差异区间。 */
OLED_Status OLED_DriverWriteBlocking(void)
{
    const uint8_t *buffer;
    uint8_t page;

    if (s_busy) {
        return OLED_BUSY;
    }
    buffer = OLED_InternalGetTransferBuffer();
    s_busy = true;

    for (page = 0U; page < OLED_PHYSICAL_PAGES; ++page) {
        uint8_t min_x = OLED_InternalGetTransferMinX(page);
        uint8_t max_x = OLED_InternalGetTransferMaxX(page);
        uint16_t length;
        uint8_t cmd[3];

        if (min_x >= OLED_PHYSICAL_WIDTH) {
            continue;
        }
        cmd[0] = (uint8_t)(0xB0U | page);
        cmd[1] = (uint8_t)(min_x & 0x0FU);
        cmd[2] = (uint8_t)(0x10U | (min_x >> 4U));

        length = (uint16_t)max_x - min_x + 1U;
        if (!oled_send_cmd(cmd, sizeof(cmd)) ||
            !oled_send_data(buffer + (uint16_t)page * OLED_PHYSICAL_WIDTH + min_x,
                            length)) {
            s_busy = false;
            return OLED_ERROR;
        }
    }
    s_busy = false;
    return OLED_OK;
}

/** 本工程不实现异步刷新。 */
OLED_Status OLED_DriverWriteIT(void)
{
    return OLED_UNSUPPORTED;
}

OLED_Status OLED_DriverWriteDMA(void)
{
    return OLED_UNSUPPORTED;
}

bool OLED_DriverIsBusy(void)
{
    return s_busy;
}

/** 阻塞发送 SSD1306 对比度命令。 */
OLED_Status OLED_DriverSetContrast(uint8_t value)
{
    uint8_t cmd[2] = { 0x81U, value };

    if (s_busy) {
        return OLED_BUSY;
    }
    return oled_send_cmd(cmd, sizeof(cmd)) ? OLED_OK : OLED_ERROR;
}

/** 阻塞关闭/点亮显示；不负责恢复帧，核心会处理。 */
OLED_Status OLED_DriverSetPowerSave(bool enable)
{
    uint8_t cmd = enable ? 0xAEU : 0xAFU;

    if (s_busy) {
        return OLED_BUSY;
    }
    if (!oled_send_cmd(&cmd, 1U)) {
        return OLED_ERROR;
    }
    s_power_save = enable;
    return OLED_OK;
}

/** 本工程无异步传输，两个回调只需存在。 */
void OLED_DriverHandleMemTxComplete(void)
{
}

void OLED_DriverHandleError(void)
{
}

} // extern "C"
