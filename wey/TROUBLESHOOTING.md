# 真实无人机连接问题排查指南

## 问题描述
模拟器测试正常，但连接真实无人机后没有数据输出。

## 可能的原因

### 1. 连接方式问题
**当前配置：** `udpin:0.0.0.0:14550`

这个配置表示监听UDP端口14550，通常用于：
- 接收QGC的UDP广播
- 接收无人机的UDP数据

**问题：**
- 如果QGC已经占用了这个端口，导出器可能无法正常工作
- 如果无人机使用的是其他连接方式（如串口、TCP），需要修改配置

### 2. 无人机状态问题
**需要满足的条件：**
- ✅ 无人机已开机
- ✅ 无人机已连接（QGC能正常连接）
- ✅ 无人机已解锁（Armed）
- ✅ 无人机有GPS定位（至少4颗卫星）
- ✅ 无人机已起飞（某些飞控只在起飞后发送位置信息）

### 3. 消息类型问题
**导出器监听的消息类型：**
- `GLOBAL_POSITION_INT`
- `ATTITUDE`
- `GPS_RAW_INT`

**可能的情况：**
- 无人机在待机状态下可能不发送这些消息
- 某些飞控只在特定模式下发送位置信息

## 排查步骤

### 步骤1：使用诊断工具
运行诊断工具检查连接：

```bash
cd d:\documents\qgroundcontrol\wey
python mavlink_diagnostic.py
```

选择连接方式，诊断工具会：
- 尝试连接
- 监听心跳消息
- 统计30秒内收到的所有消息类型
- 检查是否收到关键消息

### 步骤2：检查QGC连接
确保QGC能正常连接无人机：
1. 打开QGroundControl
2. 连接无人机
3. 检查QGC是否能显示位置信息
4. 检查QGC的连接设置（查看使用的连接方式）

### 步骤3：检查无人机状态
在QGC中检查：
- 无人机是否已解锁（Armed）
- GPS卫星数量（至少4颗）
- 飞行模式
- 是否已起飞

### 步骤4：尝试不同的连接方式

#### 选项A：监听QGC的UDP广播（推荐）
如果QGC使用UDP连接，可以监听QGC的广播：

```json
{
  "mavlink_connection": "udpin:0.0.0.0:14550"
}
```

#### 选项B：连接QGC的MAVLink转发
QGC可以转发MAVLink消息到指定端口：

1. 在QGC中设置MAVLink转发
2. 配置导出器连接到转发端口

#### 选项C：直接连接无人机
如果知道无人机的连接方式：

**串口连接：**
```json
{
  "mavlink_connection": "serial:COM3:57600"
}
```

**TCP连接：**
```json
{
  "mavlink_connection": "tcp:127.0.0.1:5760"
}
```

**UDP连接：**
```json
{
  "mavlink_connection": "udp:192.168.1.100:14550"
}
```

### 步骤5：修改导出器配置

根据诊断结果修改 `config.json`：

```json
{
  "mavlink_connection": "udpin:0.0.0.0:14550",
  "export_method": "console",
  "log_level": "DEBUG",
  "log_file": "vehicle_position_exporter.log"
}
```

将 `log_level` 设置为 `DEBUG` 可以看到更详细的日志。

### 步骤6：查看日志文件
检查 `vehicle_position_exporter.log` 文件：

```bash
type vehicle_position_exporter.log
```

查看是否有：
- 连接成功的信息
- 收到消息的日志
- 错误信息

## 常见解决方案

### 方案1：使用MAVLink转发工具
创建一个MAVLink转发工具，将无人机的数据转发到导出器：

```bash
# 使用mavproxy转发
mavproxy.py --master=串口或TCP地址 --out=udp:127.0.0.1:14550
```

### 方案2：修改QGC的UDP端口
如果QGC占用了14550端口，可以：
1. 修改QGC的UDP端口设置
2. 修改导出器监听不同的端口

### 方案3：使用TCP连接
如果无人机使用TCP连接：

```json
{
  "mavlink_connection": "tcp:127.0.0.1:5760"
}
```

### 方案4：增加调试信息
修改导出器代码，增加调试输出：

在 `_mavlink_listener` 方法中添加：

```python
self.logger.debug(f"收到消息: {msg_type}")
```

## 测试清单

使用以下清单确认问题：

- [ ] QGC能正常连接无人机
- [ ] QGC能显示无人机位置
- [ ] 无人机已解锁
- [ ] 无人机有GPS定位（4颗以上卫星）
- [ ] 无人机已起飞
- [ ] 诊断工具能收到心跳消息
- [ ] 诊断工具能收到位置消息
- [ ] 导出器能连接到MAVLink
- [ ] 导出器日志显示收到消息

## 下一步

1. **运行诊断工具**
   ```bash
   python mavlink_diagnostic.py
   ```

2. **根据诊断结果修改配置**

3. **重新启动导出器**
   ```bash
   python vehicle_position_exporter_enhanced.py --config config.json
   ```

4. **检查日志文件**
   ```bash
   type vehicle_position_exporter.log
   ```

## 联系支持

如果以上步骤都无法解决问题，请提供：
- 诊断工具的输出
- 导出器的日志文件
- QGC的连接设置
- 无人机型号和固件版本
