# KK_UI 移植 Demo（ESP32 + SSD1306）

> **适用范围：ESP32（Arduino-ESP32）上的 KK_UI 移植后 Demo。**

本仓库是 [KK_UI](https://gitee.com/keysking/kk_ui) 官方标准 Demo 的 **ESP32 移植版本**：把 Gitee 原仓库 `skills/kk-ui-use/assets/kk-ui-demo/` 的应用、字模、图标原样搬过来，配上本仓库自写的 **ESP32 + SSD1306（I²C）驱动**，用 Arduino 工具链即可编译、烧录、实机运行。

- 开源上游（**KK_UI 原仓库**）：**https://gitee.com/keysking/kk_ui**
- 依赖的图形库上游（**KK_OLED 原仓库**）：**https://gitee.com/keysking/kk_oled**
- 上游许可证：MIT（Qingdao BaudDance Technology Co., Ltd.），本仓库保留原 [LICENSE](LICENSE)

---

## 适用范围（先看这个，不符就别直接烧）

| 项目 | 本仓库支持的取值 | 说明 |
|---|---|---|
| MCU | **ESP32 DevKit（ESP-WROOM-32 / ESP32-D0WDQ6）** | Arduino-ESP32 core 4.0.0 验证 |
| 构建 | **Arduino IDE / arduino-cli**（`.ino` + `src/`） | 非 PlatformIO，非 ESP-IDF |
| 屏幕 | **SSD1306，128×64，1 bit 单色** | 页式显存，水平寻址 |
| 总线 | **I²C，地址 0x3C，SDA=GPIO21，SCL=GPIO22** | 与其它设备共总线时先 `Wire.begin` 一次 |
| 按键 | **GPIO33 → 按键 → GND，内部上拉** | 单键；短按=DOWN，长按=OK |
| 刷新 | **阻塞 I²C** | IT / DMA 入口返回 `OLED_UNSUPPORTED` |

**不适用的场景**（需要自己改驱动/参数）：

- SH1106 等非 SSD1306 控制器（列偏移、初始化不同）
- 128×32、64×48 等非 128×64 分辨率（驱动常量 + KK_UI 布局都要改）
- SPI 接口 OLED（驱动只写了 I²C）
- STM32 / ESP-IDF 等非 Arduino 工程
- 三个独立按键（UP/DOWN/OK）的面板 —— 本移植用单键模拟，见「按键」一节

---

## 效果预览

以下动图来自官方 KK_UI 运行时 + KK_OLED 图形核心在 128×64 上的真实 framebuffer（原仓库 `assets/previews/`，随仓库一起同步）：

| 首页图标选择器 | 普通菜单与嵌套导航 |
|---|---|
| ![首页图标选择器](docs/previews/home.gif) | ![普通菜单与嵌套导航](docs/previews/menu.gif) |

| 整数编辑 | 布尔开关编辑 |
|---|---|
| ![整数编辑](docs/previews/integer_editor.gif) | ![布尔开关编辑](docs/previews/bool_editor.gif) |

| 只读信息页与滚动 | 全屏自定义页、波形与进度条 |
|---|---|
| ![只读信息页与滚动](docs/previews/info_page.gif) | ![全屏自定义页、波形与进度条](docs/previews/custom_page.gif) |

| 确认框与消息框 | Toast 提示 |
|---|---|
| ![确认框与消息框](docs/previews/dialogs.gif) | ![Toast 提示](docs/previews/toast.gif) |

| 条目隐藏、禁用与返回 |
|---|
| ![条目隐藏、禁用与返回](docs/previews/menu_states.gif) |

---

## To 人类（来自原仓库 README）

如果目标工程还没有 KK_OLED，可以直接告诉你的编程 Agent（Codex、Trae 等均可）：

> 将 https://gitee.com/keysking/kk_oled 和 https://gitee.com/keysking/kk_ui 中所提供的 Skills 添加到当前工程。根据项目实际情况接入 KK_OLED 和 KK_UI，并制作kk_ui的演示Demo。

如果当前工程尚未配置屏幕通讯和按键相关引脚，则按实际情况修改并使用如下 Prompt：

> 将 https://gitee.com/keysking/kk_oled 和 https://gitee.com/keysking/kk_ui 中所提供的 Skills 添加到当前工程。根据项目实际情况接入 KK_OLED 和 KK_UI，并制作kk_ui的演示Demo。
> 需要你帮我使用如下硬件：使用<IIC1（或者IIC2、SPI等）>，SDA引脚为<PB9>，SCL引脚为<PB8>，UP按键引脚为<PB7>, DOWN按键引脚为<PB6>，OK按键引脚为<PB5>

Agent 会先检查目标工程中已有的源码、构建配置、显示刷新方式和输入硬件，再选择对应的 Skill。安装后的 KK_UI 源码属于目标工程，可以继续修改，不是不可编辑的外部二进制库。

首次接入需要初始应用时，即使只要求"移植"，没有明确产品界面需求也会接入配套标准 Demo；无需先设计菜单。已有产品界面和本地修改继续保留，有具体产品需求时按需求实现。

标准 Demo 上电停在图标首页，包含"设置""数据监测""波形""关于设备"四个入口。屏幕亮度编辑会实时控制支持该能力的 OLED，对比度修改可取消回滚；其他条目以开关、确认框、消息框、Toast 等组件名称展示。组件演示包含条目隐藏/禁用，波形进度自动运行、按方向键切换手动并显示波形页绘制 FPS。128×64 使用参考字体、图标、行高和动画。

Demo 自带应用、字模和图标，复制到项目自身源码目录后参与构建；文字和字号不变时直接复用资源。动画间隔实际控制波形速度；开关只演示临时状态。全部设置断电后恢复默认。移植时检查 `OLED_SetContrast()`：支持则接入实屏亮度，不支持则禁用条目并说明。

## To Agent（来自原仓库 README）

以下仅是建议，一切以用户的实际习惯、命令和目标工程为准：

1. 下载或克隆原仓库以及 KK_OLED 仓库。
2. 从原仓库的 `skills/` 中复制所有完整 Skill 文件夹到目标工程的 Skill 目录中，通常是 `.agents/skills/`。
3. 按客户端要求重新加载 Agent、IDE 扩展或会话，使项目级 Skills 被重新发现。
4. 根据目标工程实际情况接入 KK_OLED 与 KK_UI；平台、总线或显示控制器问题使用 KK_OLED 对应的移植 Skill 处理。不要求 KK_OLED 先显示检测画面，也不指定目标工程使用的调试、下载或测量工具。
5. 首次接入、平台迁移、输入与刷新适配或显示尺寸迁移使用 `kk-ui-port`。首次接入未指定产品界面、需要初始应用时，衔接 `kk-ui-use` 安装完整标准 Demo，不停在最小菜单。工程已有 KK_UI 或产品界面时，以现有源码和本地修改为准，不得使用 Skill 资产静默覆盖。
6. 标准 Demo 安装及首页、菜单、信息页、变量绑定、事件、提示和自定义页面使用 `kk-ui-use` 在应用层实现。标准 Demo 使用已确定的方案；产品需求尚未明确时再讨论实际业务界面。
7. 只有内置模板和自定义页被证明无法合理完成需求，且用户明确同意扩展核心后，才使用 `kk-ui-extend`。
8. 沿用目标工程已有的构建、测试、运行和验收方式，说明已经执行的结果与仍待验证的内容，不用一种证据代替另一种证据。

> 原仓库地址：**https://gitee.com/keysking/kk_ui**

---

## 本仓库做了什么（相对原仓库）

原仓库是 **Agent Skills + 平台无关 C 源码**，不提供 Arduino 库；内置 driver 只是 STM32 HAL + I2C1 + CH1116 的**参考实现**。本仓库在它的基础上补了 ESP32 侧移植：

| 层 | 来源 | 本仓库处理 |
|---|---|---|
| KK_UI 运行时 `src/kk_ui_*.c/.h` | 原仓库 `kk-ui-port/assets/kk-ui-runtime/` | 原样复制，**未改** |
| KK_OLED 图形核心 `src/kk_oled*.c/.h` | 原仓库 `kk-oled-port/assets/kk-oled-runtime/` | 原样复制，**未改** |
| Demo 应用 `kk_ui_app.c/.h`、字模 `kk_ui_fonts.c`、图标 `kk_home_icons.h` | 原仓库标准 Demo 资产 | 原样复制，**未改** |
| 驱动 `src/kk_oled_driver.cpp/.h` | 本仓库新增 | **ESP32 SSD1306 I²C 阻塞驱动**（替换 STM32/CH1116 参考实现） |
| `src/kk_ui_config.h` | 原仓库配置 | 仅把 `KK_UI_REFRESH_MODE` 改为 `KK_UI_REFRESH_BLOCKING` |
| `kk-ui-demo.ino` | 本仓库新增 | Arduino 入口：I2C + OLED_Init + KK_UI_Init + 主循环 |

---

## 目录

```text
kk-ui-demo/
  kk-ui-demo.ino          入口：I2C + OLED_Init + KK_UI_Init + 主循环
  README.md               本文件
  LICENSE                 上游 MIT 许可证
  src/
    kk_oled.* kk_ui.*     KK_OLED / KK_UI 运行时（上游源码）
    kk_oled_driver.cpp    ESP32 SSD1306 I2C 驱动（阻塞刷新，本仓库实现）
    kk_ui_app.c/.h        官方 Demo 应用（首页 4 入口 / 菜单 / 对话框 / Toast / 波形页）
    kk_ui_fonts.c         官方 Demo 字模
    kk_home_icons.h       首页图标
  docs/previews/*.gif     官方效果预览动图
```

---

## 硬件与按键

| 项目 | 取值 |
|---|---|
| 主控 | ESP32 DevKit（ESP-WROOM-32） |
| OLED | SSD1306 128×64，I²C 地址 0x3C |
| I²C | SDA = GPIO21，SCL = GPIO22 |
| 按键 | GPIO33 → GND，`INPUT_PULLUP`，按下为低 |

官方 Demo 原生是 **UP / DOWN / OK 三键**；本移植只用一个按键，映射如下：

| 动作 | 映射到 KK_UI |
|---|---|
| 短按（< 2 s） | `KK_UI_KEY_DOWN`（下移 / 切换焦点 / 加值） |
| 长按（≥ 2 s） | `KK_UI_KEY_OK`（进入 / 确认 / 退出） |

进入菜单后仍可用「返回」项退出。要接三个按键，把 `kk-ui-demo.ino` 里的单键逻辑换成三个引脚即可，KK_UI 原生支持。

---

## 编译与烧录

依赖：**Arduino-ESP32 core 4.0.0**（仅用内置 `Wire` 库，无第三方库）。

```powershell
$cli = "$env:LOCALAPPDATA\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
$cfg = "$env:USERPROFILE\.arduinoIDE\arduino-cli.yaml"
& $cli --config-file $cfg compile --fqbn "esp32:esp32:esp32" <本目录>
```

已验证编译结果：`Sketch uses 341421 bytes (26%) of program storage space.`

烧录（COM 口按实际改）：

```powershell
& $cli --config-file $cfg upload -p COM3 --fqbn "esp32:esp32:esp32" <本目录>
```

---

## 页面内容

- 首页四个图标入口：设置、数据监测、波形、关于设备
- 设置菜单：屏幕亮度（10–100%，实时预览对比度）、开关、组件演示、确认框、消息框、Toast
- 组件演示：动画间隔、显示条目、禁用条目、操作示例
- 数据监测：运行时间、亮度参数、开关状态、动画间隔、亮度控制状态
- 波形：自动/手动进度条 + FPS 统计

---

## 说明与已知限制

- 驱动只实现**阻塞刷新**，IT/DMA 返回 `OLED_UNSUPPORTED`；KK_UI 已相应设为阻塞模式。
- 单键方案不能上移（只能循环下移），这是单按键的固有限制。
- 屏幕亮度通过 `OLED_SetContrast()` 已接入实屏；Demo 中"亮度控制状态"按驱动能力显示。
- 本仓库仅完成**编译验证**；烧录与实屏显示请在目标硬件上自行验证。
- 本仓库不是 KK_UI 官方发布，只是按官方 Skill 流程完成的 **ESP32 移植示例**。原仓库地址：**https://gitee.com/keysking/kk_ui**

---

## 许可

上游 KK_UI / KK_OLED 为 MIT，见 [LICENSE](LICENSE)。本仓库新增的 ESP32 驱动与入口同样以 MIT 提供。
