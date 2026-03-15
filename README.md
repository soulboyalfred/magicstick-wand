# MagicStick - 哈利波特魔杖智能家居控制系统

用魔杖手势控制米家智能设备。

## 功能特性

- 🎯 手势识别：上挥开灯、下挥关灯、画圈切换、Z字形切换场景
- 📡 WiFi通信：通过MQTT协议与Home Assistant通信
- 🔧 可扩展：支持自定义手势训练

## 硬件需求

| 组件 | 型号 | 数量 | 参考价格 |
|------|------|------|----------|
| 主控板 | ESP32 DevKit | 1 | ~30元 |
| 传感器 | MPU6050 | 1 | ~15元 |
| 电池 | 3.7V锂电池 | 1 | ~10元 |
| 3D打印外壳 | 魔杖形状 | 1 | ~20元 |

详细采购清单见 [HARDWARE.md](HARDWARE.md)

## 引脚连接

```
ESP32        MPU6050
----------------------
3.3V   -->   VCC
GND    -->   GND
GPIO21 -->   SDA
GPIO22 -->   SCL
```

## 软件环境

- PlatformIO
- VSCode + PlatformIO IDE 插件
- Python 3.11 + 虚拟环境
- Home Assistant (集成米家设备)

## 项目结构

```
magicstick-wand/
├── src/
│   ├── main.cpp          # 主程序 (ESP32)
│   └── gesture.cpp       # 手势识别算法
├── include/
│   └── gesture.h        # 手势识别头文件
├── mi_integration/      # 米家集成
│   ├── magic_wand_mi.py          # 米家API直接控制
│   └── magic_wand_mi_via_ha.py   # 通过HA控制米家
├── train_model/
│   ├── train.py         # 模型训练脚本
│   └── collect_data.py  # 数据收集脚本
├── venv/                # 主程序虚拟环境
├── venv_train/          # 训练虚拟环境
├── requirements.txt     # 主程序依赖
├── HARDWARE.md         # 硬件采购清单
├── platformio.ini       # 项目配置
└── README.md           # 项目文档
```

## 快速开始

### 1. 编译上传

```bash
pio run --target upload
```

### 2. 配置WiFi

编辑 `src/main.cpp` 中的:
```cpp
#define WIFI_SSID "Your_WiFi_SSID"
#define WIFI_PASSWORD "Your_WiFi_Password"
```

### 3. 配置MQTT

```cpp
#define MQTT_SERVER "192.168.1.x"  // Home Assistant IP
```

### 4. 配置米家集成

#### 方案A: 通过Home Assistant (推荐)

1. 安装 Home Assistant
2. 在HA中添加米家集成 (Settings > Devices > Add Integration > Xiaomi)
3. 配置MQTT

```bash
# 激活虚拟环境
magicstick-wand\venv\Scripts\activate.bat

# 运行集成
python mi_integration\magic_wand_mi_via_ha.py
```

#### 方案B: 直接调用米家API

编辑 `mi_integration\magic_wand_mi.py`:
```python
MI_USER = "your_xiaomi_email"
MI_PASSWORD = "your_password"
MI_DEVICE_ID = "your_device_id"
```

## 手势说明

| 手势 | 动作 |
|------|------|
| 向上挥动 | 开灯 |
| 向下挥动 | 关灯 |
| 画圈 | 切换灯状态 |
| Z字形 | 切换场景 |
| 摇晃 | 调亮灯光 |

## 训练自定义手势

### 步骤1: 收集数据

```bash
# 激活训练虚拟环境
magicstick-wand\venv_train\Scripts\activate.bat

# 运行数据收集
python train_model\collect_data.py
```

按照提示选择串口，然后按指示做每个手势。

### 步骤2: 训练模型

```bash
# 运行训练
python train_model\train.py
```

## 常见问题

Q: 编译报错 "Arduino.h not found"
A: 运行 `pio pkg install` 下载依赖库

Q: 无法连接MQTT
A: 检查WiFi和MQTT服务器配置

Q: VSCode显示错误但编译正常
A: 这是LSP插件未加载PlatformIO库导致的，实际编译不受影响

## 技术细节

### 手势识别算法

- **Swipe Up/Down**: 检测Y轴加速度变化方向
- **Circle**: 检测X轴过零点次数
- **Zigzag**: 检测X轴方向变化次数

### MQTT通信格式

```json
{
  "gesture": "swipe_up",
  "timestamp": 1234567890
}
```
