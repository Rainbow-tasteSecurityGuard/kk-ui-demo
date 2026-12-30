// ------------------------------------------------------------
// KK_UI 标准 Demo（ESP32 + SSD1306 128x64 I2C 0x3C）
//   硬件：SDA=21 SCL=22；按键=GPIO33 对 GND（内部上拉）
//   单键映射：短按(<2s) = DOWN 下移，长按(>=2s) = OK 确定
//   运行时：KK_OLED（阻塞 I2C）+ KK_UI（菜单/对话框/Toast/自定义页）
// ------------------------------------------------------------
#include <Arduino.h>
#include <Wire.h>

#include "src/kk_oled.h"
#include "src/kk_ui.h"
extern "C" {
#include "src/kk_ui_app.h"
}

#define PIN_I2C_SDA   21
#define PIN_I2C_SCL   22
#define PIN_BTN       33

#define BTN_DEBOUNCE_MS  40
#define BTN_LONG_MS      2000

static bool g_btnRaw = false;
static bool g_btnStable = false;
static uint32_t g_btnChangeMs = 0;
static uint32_t g_btnPressMs = 0;
static bool g_btnLongFired = false;
static uint8_t g_keyPulse = 0;
static uint32_t g_btnPulseUntil = 0;

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("=== KK_UI standard demo ===");

  pinMode(PIN_BTN, INPUT_PULLUP);

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  Wire.setTimeOut(50);
  Wire.setClock(400000);

  if (OLED_Init() != OLED_OK) {
    Serial.println("[OLED] init failed");
  } else {
    Serial.println("[OLED] init OK (SSD1306 128x64 @0x3C)");
  }

  KK_UI_AppReset(millis());
  KK_UI_Status st = KK_UI_Init(KK_UI_AppGet());
  Serial.printf("[UI] KK_UI_Init: %d\n", (int)st);
}

void loop() {
  uint32_t now = millis();

  // ---- 单键 -> KK_UI 键脉冲 ----
  bool rawLow = (digitalRead(PIN_BTN) == LOW);
  if (rawLow != g_btnRaw) {
    g_btnRaw = rawLow;
    g_btnChangeMs = now;
  }
  uint8_t keys = 0;
  if (now - g_btnChangeMs >= BTN_DEBOUNCE_MS && g_btnRaw != g_btnStable) {
    g_btnStable = g_btnRaw;
    if (g_btnStable) {
      g_btnPressMs = now;
      g_btnLongFired = false;
    } else {
      uint32_t held = now - g_btnPressMs;
      if (!g_btnLongFired && held >= BTN_DEBOUNCE_MS && held < BTN_LONG_MS) {
        g_keyPulse = KK_UI_KEY_DOWN;       // 短按 = 下移
        g_btnPulseUntil = now + 60;
      }
    }
  }
  if (g_btnStable && !g_btnLongFired && (now - g_btnPressMs) >= BTN_LONG_MS) {
    g_btnLongFired = true;
    g_keyPulse = KK_UI_KEY_OK;             // 长按 = 确定
    g_btnPulseUntil = now + 60;
  }
  if (g_keyPulse && (int32_t)(now - g_btnPulseUntil) >= 0) g_keyPulse = 0;
  keys = g_keyPulse;

  KK_UI_Input in;
  in.keys = keys;
  in.encoder_delta = 0;

  KK_UI_AppUpdate(now);
  KK_UI_Status st = KK_UI_Update(now, in);
  (void)st;
  KK_UI_AppProcessEvents();
}
