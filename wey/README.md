# Vehicle Position Exporter

从QGroundControl导出无人机位置信息（经纬度、航向等）到后台，无需修改QGC代码。

## 文件说明

- `vehicle_position_exporter_enhanced.py` - 主程序
- `config.json` - 配置文件
- `requirements.txt` - Python依赖
- `mavlink_simulator.py` - MAVLink消息模拟器（用于测试）
- `README.md` - 使用说明

## 快速开始

### 1. 安装依赖（已安装可跳过）

```bash
pip install -r requirements.txt
```

### 2. 配置

编辑 `config.json`：

```json
{
    "mavlink_connection": "udpin:0.0.0.0:14550",
    "export_method": "console",
    "export_interval_ms": 100,
    "log_level": "INFO"
}
```

**导出方式：**
- `console` - 输出到控制台（默认，用于测试）
- `http` - 发送到HTTP API
- `websocket` - 通过WebSocket发送
- `file` - 保存到文件
- `kafka` - 发送到Kafka

### 3. 运行

```bash
python vehicle_position_exporter_enhanced.py --config config.json
```

### 4. 在QGC中连接无人机

确保QGC正在运行并已连接到无人机，程序会自动监听并导出位置数据。

## 测试（无需真实无人机）

如果没有真实无人机，可以使用模拟器进行测试：

### 1. 启动导出器

```bash
python vehicle_position_exporter_enhanced.py --config config.json
```

### 2. 运行模拟器

在另一个终端运行：

```bash
python mavlink_simulator.py
```

### 3. 模拟器参数

```bash
python mavlink_simulator.py --help
```

**参数说明：**
- `--host, -H` - 目标主机地址（默认：localhost）
- `--port, -p` - 目标端口（默认：14550）
- `--duration, -d` - 持续时间（秒，默认：60）
- `--interval, -i` - 发送间隔（秒，默认：0.1）

**示例：**
```bash
# 运行10秒，每0.2秒发送一次
python mavlink_simulator.py --duration 10 --interval 0.2

# 发送到远程主机
python mavlink_simulator.py --host 192.168.1.100 --port 14550
```

模拟器会发送以下MAVLink消息：
- **GLOBAL_POSITION_INT** - 全局位置信息
- **ATTITUDE** - 姿态信息
- **GPS_RAW_INT** - GPS原始数据

## 导出的数据

### GLOBAL_POSITION_INT（全局位置）
```json
{
    "timestamp": "2024-01-01T12:00:00.000Z",
    "message_type": "GLOBAL_POSITION_INT",
    "system_id": 1,
    "component_id": 1,
    "latitude": 39.9042,
    "longitude": 116.4074,
    "altitude": 100.0,
    "relative_altitude": 50.0,
    "heading": 180.0,
    "ground_speed": 10.5
}
```

### ATTITUDE（姿态）
```json
{
    "timestamp": "2024-01-01T12:00:00.000Z",
    "message_type": "ATTITUDE",
    "system_id": 1,
    "component_id": 1,
    "roll": 0.1,
    "pitch": 0.05,
    "yaw": 3.14,
    "rollspeed": 0.01,
    "pitchspeed": 0.005,
    "yawspeed": 0.02
}
```

### GPS_RAW_INT（GPS数据）
```json
{
    "timestamp": "2024-01-01T12:00:00.000Z",
    "message_type": "GPS_RAW_INT",
    "system_id": 1,
    "component_id": 1,
    "latitude": 39.9042,
    "longitude": 116.4074,
    "altitude": 100.0,
    "satellites_visible": 12,
    "fix_type": 3,
    "eph": 1.5,
    "epv": 2.0
}
```

## 配置选项

| 参数 | 说明 | 默认值 |
|------|------|--------|
| `mavlink_connection` | MAVLink连接地址 | `udpin:0.0.0.0:14550` |
| `export_method` | 导出方式 | `console` |
| `export_interval_ms` | 导出间隔（毫秒） | `100` |
| `log_level` | 日志级别 | `INFO` |
| `log_file` | 日志文件路径 | `vehicle_position_exporter.log` |

## 使用示例

### 示例1：输出到控制台

```json
{
    "export_method": "console"
}
```

### 示例2：发送到HTTP API

```json
{
    "export_method": "http",
    "http_url": "http://localhost:8080/api/vehicle/position"
}
```

### 示例3：保存到文件

```json
{
    "export_method": "file",
    "output_file": "vehicle_positions.jsonl"
}
```

## 工作原理

1. 监听QGC与无人机之间的MAVLink通信
2. 提取位置、姿态、GPS等数据
3. 通过配置的方式导出到后台
4. 通过`export_interval_ms`控制导出频率

## 系统要求

- Python 3.6+
- pymavlink
- requests
- websocket-client

## 故障排除

### 无法连接到MAVLink
- 检查QGC是否正在运行
- 确认MAVLink端口配置正确（默认14550）
- 检查防火墙设置

### 没有数据导出
- 检查日志文件：`vehicle_position_exporter.log`
- 确认QGC已连接到无人机
- 检查网络连接（如果使用HTTP/WebSocket）

### 性能问题
- 增加`export_interval_ms`值（如改为500或1000）
- 减少`message_types`中的消息类型

## 高级功能

增强版支持以下高级功能（通过config.json配置）：

- 批量导出（`batch_export`）
- 数据过滤（`enable_filtering`）
- 自动重试（`enable_retry`）
- 统计信息（`enable_statistics`）
- 文件轮转（`file_rotation`）

详细配置请参考代码中的`DEFAULT_CONFIG`部分。

## 许可证

遵循与QGroundControl相同的许可证。
