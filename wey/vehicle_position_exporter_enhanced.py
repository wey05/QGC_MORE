"""
无人机位置信息导出脚本 - 增强版
支持从配置文件读取配置，并提供更多功能

使用方法:
    python vehicle_position_exporter_enhanced.py --config config.json

依赖:
    pip install pymavlink requests websocket-client
"""

import json
import time
import threading
import requests
import websocket
from datetime import datetime
from pymavlink import mavutil
from queue import Queue
import logging
import argparse
import os
from typing import Dict, Any, Optional

# 默认配置
DEFAULT_CONFIG = {
    # MAVLink连接配置
    'mavlink_connection': 'udpin:0.0.0.0:14550',
    
    # 导出方式选择: 'http', 'websocket', 'file', 'console', 'kafka'
    'export_method': 'http',
    
    # HTTP导出配置
    'http_url': 'http://localhost:8080/api/vehicle/position',
    'http_timeout': 5,
    'http_headers': {
        'Content-Type': 'application/json',
        'User-Agent': 'QGC-Position-Exporter/1.0'
    },
    
    # WebSocket导出配置
    'websocket_url': 'ws://localhost:8080/ws/vehicle/position',
    'websocket_reconnect_interval': 5,
    
    # 文件导出配置
    'output_file': 'vehicle_positions.jsonl',
    'file_rotation': False,
    'file_max_size_mb': 100,
    
    # Kafka导出配置
    'kafka_bootstrap_servers': 'localhost:9092',
    'kafka_topic': 'vehicle_positions',
    
    # 数据过滤配置
    'enable_filtering': False,
    'filter_min_altitude': 0,
    'filter_max_altitude': 10000,
    'filter_min_speed': 0,
    'filter_max_speed': 100,
    
    # 导出频率限制 (毫秒)
    'export_interval_ms': 100,
    
    # 消息类型过滤
    'message_types': ['GLOBAL_POSITION_INT', 'ATTITUDE', 'GPS_RAW_INT'],
    
    # 日志配置
    'log_level': 'INFO',
    'log_file': 'vehicle_position_exporter.log',
    'log_max_bytes': 10485760,  # 10MB
    'log_backup_count': 5,
    
    # 性能配置
    'queue_max_size': 1000,
    'batch_export': False,
    'batch_size': 10,
    'batch_timeout_ms': 1000,
    
    # 重试配置
    'enable_retry': True,
    'max_retries': 3,
    'retry_delay_ms': 1000,
    
    # 统计配置
    'enable_statistics': True,
    'statistics_interval_ms': 60000
}

class EnhancedVehiclePositionExporter:
    def __init__(self, config: Dict[str, Any]):
        self.config = {**DEFAULT_CONFIG, **config}
        self.position_queue = Queue(maxsize=self.config['queue_max_size'])
        self.last_export_time = 0
        self.running = False
        self.ws_connection = None
        self.kafka_producer = None
        
        # 统计信息
        self.statistics = {
            'messages_received': 0,
            'messages_exported': 0,
            'export_errors': 0,
            'last_position': None,
            'start_time': None
        }
        
        self._setup_logging()
        
    def _setup_logging(self):
        """配置日志"""
        log_handlers = [
            logging.StreamHandler()
        ]
        
        if self.config['log_file']:
            from logging.handlers import RotatingFileHandler
            log_handlers.append(
                RotatingFileHandler(
                    self.config['log_file'],
                    maxBytes=self.config['log_max_bytes'],
                    backupCount=self.config['log_backup_count']
                )
            )
        
        logging.basicConfig(
            level=getattr(logging, self.config['log_level']),
            format='%(asctime)s - %(name)s - %(levelname)s - %(message)s',
            handlers=log_handlers
        )
        self.logger = logging.getLogger('EnhancedVehiclePositionExporter')
        
    def start(self):
        """启动导出器"""
        self.running = True
        self.statistics['start_time'] = datetime.utcnow()
        self.logger.info("启动增强版无人机位置信息导出器")
        self.logger.info(f"配置: {json.dumps(self.config, indent=2)}")
        
        # 启动MAVLink监听线程
        mavlink_thread = threading.Thread(target=self._mavlink_listener, daemon=True)
        mavlink_thread.start()
        
        # 启动导出线程
        export_thread = threading.Thread(target=self._export_worker, daemon=True)
        export_thread.start()
        
        # 启动统计线程
        if self.config['enable_statistics']:
            stats_thread = threading.Thread(target=self._statistics_worker, daemon=True)
            stats_thread.start()
        
        # 如果使用WebSocket，建立连接
        if self.config['export_method'] == 'websocket':
            self._connect_websocket()
        
        # 如果使用Kafka，初始化producer
        if self.config['export_method'] == 'kafka':
            self._init_kafka()
        
        try:
            while self.running:
                time.sleep(1)
        except KeyboardInterrupt:
            self.stop()
            
    def stop(self):
        """停止导出器"""
        self.running = False
        self.logger.info("停止增强版无人机位置信息导出器")
        
        if self.ws_connection:
            self.ws_connection.close()
            
        if self.kafka_producer:
            self.kafka_producer.close()
            
        # 输出最终统计信息
        self._log_statistics()
        
    def _mavlink_listener(self):
        """监听MAVLink消息"""
        self.logger.info(f"连接到MAVLink: {self.config['mavlink_connection']}")
        
        try:
            mav_connection = mavutil.mavlink_connection(self.config['mavlink_connection'])
            self.logger.info("MAVLink连接成功")
            
            message_count = 0
            last_stats_time = time.time()
            
            while self.running:
                msg = mav_connection.recv_match()
                if msg is None:
                    continue
                
                message_count += 1
                msg_type = msg.get_type()
                
                # 调试模式：显示所有消息类型
                if self.config.get('debug_mode', False):
                    if message_count == 1:
                        self.logger.info(f"开始接收消息...")
                    
                    if self.config.get('show_all_messages', False):
                        self.logger.debug(f"收到消息 #{message_count}: {msg_type}")
                    
                    # 每100条消息输出一次统计
                    if message_count % 100 == 0:
                        elapsed = time.time() - last_stats_time
                        rate = message_count / elapsed if elapsed > 0 else 0
                        self.logger.info(f"已接收 {message_count} 条消息，速率: {rate:.1f} 消息/秒")
                
                # 检查消息类型是否在过滤列表中
                if msg_type not in self.config['message_types']:
                    continue
                    
                # 处理不同类型的消息
                if msg_type == 'GLOBAL_POSITION_INT':
                    self.logger.debug(f"处理 GLOBAL_POSITION_INT 消息")
                    self._process_global_position(msg)
                elif msg_type == 'ATTITUDE':
                    self.logger.debug(f"处理 ATTITUDE 消息")
                    self._process_attitude(msg)
                elif msg_type == 'GPS_RAW_INT':
                    self.logger.debug(f"处理 GPS_RAW_INT 消息")
                    self._process_gps_raw(msg)
                elif msg_type == 'HEARTBEAT':
                    self.logger.debug(f"收到心跳消息 - 系统: {msg.get_srcSystem()}, 组件: {msg.get_srcComponent()}")
                elif msg_type == 'SYS_STATUS':
                    self.logger.debug(f"收到系统状态消息")
                    
        except Exception as e:
            self.logger.error(f"MAVLink监听错误: {e}")
            import traceback
            self.logger.error(traceback.format_exc())
            
    def _process_global_position(self, msg):
        """处理全局位置消息"""
        position_data = {
            'timestamp': datetime.utcnow().isoformat() + 'Z',
            'message_type': 'GLOBAL_POSITION_INT',
            'system_id': msg.get_srcSystem(),
            'component_id': msg.get_srcComponent(),
            'latitude': msg.lat / 1e7,
            'longitude': msg.lon / 1e7,
            'altitude': msg.alt / 1e3,
            'relative_altitude': msg.relative_alt / 1e3,
            'heading': msg.hdg / 100 if msg.hdg != 65535 else None,
            'ground_speed': (msg.vx ** 2 + msg.vy ** 2) ** 0.5 / 100
        }
        
        self._add_to_queue(position_data)
        
    def _process_attitude(self, msg):
        """处理姿态消息"""
        attitude_data = {
            'timestamp': datetime.utcnow().isoformat() + 'Z',
            'message_type': 'ATTITUDE',
            'system_id': msg.get_srcSystem(),
            'component_id': msg.get_srcComponent(),
            'roll': msg.roll,
            'pitch': msg.pitch,
            'yaw': msg.yaw,
            'rollspeed': msg.rollspeed,
            'pitchspeed': msg.pitchspeed,
            'yawspeed': msg.yawspeed
        }
        
        self._add_to_queue(attitude_data)
        
    def _process_gps_raw(self, msg):
        """处理GPS原始数据"""
        gps_data = {
            'timestamp': datetime.utcnow().isoformat() + 'Z',
            'message_type': 'GPS_RAW_INT',
            'system_id': msg.get_srcSystem(),
            'component_id': msg.get_srcComponent(),
            'latitude': msg.lat / 1e7,
            'longitude': msg.lon / 1e7,
            'altitude': msg.alt / 1e3,
            'satellites_visible': msg.satellites_visible,
            'fix_type': msg.fix_type,
            'eph': msg.eph / 100,
            'epv': msg.epv / 100
        }
        
        self._add_to_queue(gps_data)
        
    def _add_to_queue(self, data: Dict[str, Any]):
        """添加数据到队列"""
        try:
            # 应用数据过滤
            if self.config['enable_filtering'] and not self._pass_filter(data):
                return
                
            self.position_queue.put(data, block=False)
            self.statistics['messages_received'] += 1
            
        except Exception as e:
            self.logger.warning(f"队列已满，丢弃数据: {e}")
            
    def _pass_filter(self, data: Dict[str, Any]) -> bool:
        """检查数据是否通过过滤"""
        msg_type = data.get('message_type')
        
        if msg_type == 'GLOBAL_POSITION_INT':
            altitude = data.get('altitude', 0)
            speed = data.get('ground_speed', 0)
            
            if altitude < self.config['filter_min_altitude'] or \
               altitude > self.config['filter_max_altitude']:
                return False
                
            if speed < self.config['filter_min_speed'] or \
               speed > self.config['filter_max_speed']:
                return False
                
        return True
        
    def _export_worker(self):
        """导出工作线程"""
        self.logger.info(f"启动导出工作线程，方法: {self.config['export_method']}")
        
        if self.config['batch_export']:
            self._batch_export_worker()
        else:
            self._single_export_worker()
            
    def _single_export_worker(self):
        """单条数据导出工作线程"""
        while self.running:
            try:
                if not self.position_queue.empty():
                    current_time = time.time() * 1000
                    
                    if current_time - self.last_export_time >= self.config['export_interval_ms']:
                        data = self.position_queue.get()
                        self._export_data(data)
                        self.last_export_time = current_time
                else:
                    time.sleep(0.01)
                    
            except Exception as e:
                self.logger.error(f"导出错误: {e}")
                time.sleep(1)
                
    def _batch_export_worker(self):
        """批量数据导出工作线程"""
        batch = []
        last_batch_time = time.time() * 1000
        
        while self.running:
            try:
                if not self.position_queue.empty():
                    data = self.position_queue.get()
                    batch.append(data)
                    
                    current_time = time.time() * 1000
                    
                    if len(batch) >= self.config['batch_size'] or \
                       current_time - last_batch_time >= self.config['batch_timeout_ms']:
                        self._export_batch(batch)
                        batch = []
                        last_batch_time = current_time
                else:
                    time.sleep(0.01)
                    
            except Exception as e:
                self.logger.error(f"批量导出错误: {e}")
                time.sleep(1)
                
    def _export_batch(self, batch: list):
        """导出批量数据"""
        method = self.config['export_method']
        
        if method == 'http':
            self._export_http_batch(batch)
        elif method == 'file':
            for data in batch:
                self._export_file(data)
        elif method == 'kafka':
            self._export_kafka_batch(batch)
        else:
            # 其他方法不支持批量，逐条导出
            for data in batch:
                self._export_data(data)
                
    def _export_data(self, data: Dict[str, Any]):
        """导出单条数据"""
        method = self.config['export_method']
        
        if method == 'http':
            self._export_http(data)
        elif method == 'websocket':
            self._export_websocket(data)
        elif method == 'file':
            self._export_file(data)
        elif method == 'console':
            self._export_console(data)
        elif method == 'kafka':
            self._export_kafka(data)
        else:
            self.logger.warning(f"未知的导出方法: {method}")
            
    def _export_http(self, data: Dict[str, Any]):
        """通过HTTP导出数据"""
        self._export_with_retry(lambda: self._http_request(data))
        
    def _export_http_batch(self, batch: list):
        """通过HTTP批量导出数据"""
        self._export_with_retry(lambda: self._http_request_batch(batch))
        
    def _http_request(self, data: Dict[str, Any]):
        """HTTP请求"""
        response = requests.post(
            self.config['http_url'],
            json=data,
            headers=self.config['http_headers'],
            timeout=self.config['http_timeout']
        )
        
        if response.status_code == 200:
            self.logger.debug(f"HTTP导出成功: {data['message_type']}")
            self.statistics['messages_exported'] += 1
        else:
            raise Exception(f"HTTP导出失败，状态码: {response.status_code}")
            
    def _http_request_batch(self, batch: list):
        """HTTP批量请求"""
        response = requests.post(
            self.config['http_url'],
            json=batch,
            headers=self.config['http_headers'],
            timeout=self.config['http_timeout']
        )
        
        if response.status_code == 200:
            self.logger.debug(f"HTTP批量导出成功: {len(batch)}条")
            self.statistics['messages_exported'] += len(batch)
        else:
            raise Exception(f"HTTP批量导出失败，状态码: {response.status_code}")
            
    def _export_with_retry(self, export_func):
        """带重试的导出"""
        max_retries = self.config['max_retries'] if self.config['enable_retry'] else 1
        
        for attempt in range(max_retries):
            try:
                export_func()
                return
            except Exception as e:
                if attempt < max_retries - 1:
                    delay = self.config['retry_delay_ms'] / 1000
                    self.logger.warning(f"导出失败，{delay}秒后重试 ({attempt + 1}/{max_retries}): {e}")
                    time.sleep(delay)
                else:
                    self.logger.error(f"导出失败，已达到最大重试次数: {e}")
                    self.statistics['export_errors'] += 1
                    
    def _export_websocket(self, data: Dict[str, Any]):
        """通过WebSocket导出数据"""
        try:
            if self.ws_connection and self.ws_connection.sock and self.ws_connection.sock.connected:
                self.ws_connection.send(json.dumps(data))
                self.logger.debug(f"WebSocket导出成功: {data['message_type']}")
                self.statistics['messages_exported'] += 1
            else:
                self.logger.warning("WebSocket连接未建立，尝试重新连接")
                self._connect_websocket()
                
        except Exception as e:
            self.logger.error(f"WebSocket导出错误: {e}")
            self.statistics['export_errors'] += 1
            
    def _export_file(self, data: Dict[str, Any]):
        """导出到文件"""
        try:
            with open(self.config['output_file'], 'a') as f:
                f.write(json.dumps(data) + '\n')
            self.logger.debug(f"文件导出成功: {data['message_type']}")
            self.statistics['messages_exported'] += 1
            
            # 检查文件大小
            if self.config['file_rotation']:
                self._check_file_rotation()
                
        except Exception as e:
            self.logger.error(f"文件导出错误: {e}")
            self.statistics['export_errors'] += 1
            
    def _check_file_rotation(self):
        """检查文件轮转"""
        try:
            file_size = os.path.getsize(self.config['output_file'])
            max_size = self.config['file_max_size_mb'] * 1024 * 1024
            
            if file_size >= max_size:
                timestamp = datetime.now().strftime('%Y%m%d_%H%M%S')
                new_file = f"{self.config['output_file']}.{timestamp}"
                os.rename(self.config['output_file'], new_file)
                self.logger.info(f"文件轮转: {new_file}")
                
        except Exception as e:
            self.logger.error(f"文件轮转错误: {e}")
            
    def _export_console(self, data: Dict[str, Any]):
        """导出到控制台"""
        print(json.dumps(data, indent=2))
        self.statistics['messages_exported'] += 1
        
    def _init_kafka(self):
        """初始化Kafka producer"""
        try:
            from kafka import KafkaProducer
            self.kafka_producer = KafkaProducer(
                bootstrap_servers=self.config['kafka_bootstrap_servers'],
                value_serializer=lambda v: json.dumps(v).encode('utf-8')
            )
            self.logger.info("Kafka producer初始化成功")
        except ImportError:
            self.logger.error("kafka-python未安装，无法使用Kafka导出")
        except Exception as e:
            self.logger.error(f"Kafka初始化错误: {e}")
            
    def _export_kafka(self, data: Dict[str, Any]):
        """通过Kafka导出数据"""
        try:
            if self.kafka_producer:
                self.kafka_producer.send(
                    self.config['kafka_topic'],
                    value=data
                )
                self.logger.debug(f"Kafka导出成功: {data['message_type']}")
                self.statistics['messages_exported'] += 1
        except Exception as e:
            self.logger.error(f"Kafka导出错误: {e}")
            self.statistics['export_errors'] += 1
            
    def _export_kafka_batch(self, batch: list):
        """通过Kafka批量导出数据"""
        try:
            if self.kafka_producer:
                for data in batch:
                    self.kafka_producer.send(
                        self.config['kafka_topic'],
                        value=data
                    )
                self.logger.debug(f"Kafka批量导出成功: {len(batch)}条")
                self.statistics['messages_exported'] += len(batch)
        except Exception as e:
            self.logger.error(f"Kafka批量导出错误: {e}")
            self.statistics['export_errors'] += 1
            
    def _connect_websocket(self):
        """连接WebSocket"""
        try:
            self.ws_connection = websocket.WebSocketApp(
                self.config['websocket_url'],
                on_open=self._on_ws_open,
                on_message=self._on_ws_message,
                on_error=self._on_ws_error,
                on_close=self._on_ws_close
            )
            
            ws_thread = threading.Thread(
                target=self.ws_connection.run_forever,
                daemon=True
            )
            ws_thread.start()
            
        except Exception as e:
            self.logger.error(f"WebSocket连接错误: {e}")
            
    def _on_ws_open(self, ws):
        """WebSocket连接打开回调"""
        self.logger.info("WebSocket连接已建立")
        
    def _on_ws_message(self, ws, message):
        """WebSocket消息回调"""
        self.logger.debug(f"收到WebSocket消息: {message}")
        
    def _on_ws_error(self, ws, error):
        """WebSocket错误回调"""
        self.logger.error(f"WebSocket错误: {error}")
        
    def _on_ws_close(self, ws, close_status_code, close_msg):
        """WebSocket关闭回调"""
        self.logger.info("WebSocket连接已关闭")
        
    def _statistics_worker(self):
        """统计工作线程"""
        interval = self.config['statistics_interval_ms'] / 1000
        
        while self.running:
            time.sleep(interval)
            self._log_statistics()
            
    def _log_statistics(self):
        """输出统计信息"""
        if not self.config['enable_statistics']:
            return
            
        elapsed = (datetime.utcnow() - self.statistics['start_time']).total_seconds() if self.statistics['start_time'] else 0
        
        stats = {
            '运行时间(秒)': round(elapsed, 2),
            '接收消息数': self.statistics['messages_received'],
            '导出消息数': self.statistics['messages_exported'],
            '导出错误数': self.statistics['export_errors'],
            '成功率(%)': round(self.statistics['messages_exported'] / max(self.statistics['messages_received'], 1) * 100, 2),
            '队列大小': self.position_queue.qsize()
        }
        
        self.logger.info(f"统计信息: {json.dumps(stats, ensure_ascii=False)}")


def load_config(config_file: str) -> Dict[str, Any]:
    """加载配置文件"""
    try:
        with open(config_file, 'r', encoding='utf-8') as f:
            config = json.load(f)
        return config
    except FileNotFoundError:
        print(f"配置文件不存在: {config_file}")
        print("使用默认配置")
        return {}
    except json.JSONDecodeError as e:
        print(f"配置文件格式错误: {e}")
        print("使用默认配置")
        return {}


def main():
    """主函数"""
    parser = argparse.ArgumentParser(description='无人机位置信息导出器 - 增强版')
    parser.add_argument('--config', '-c', default='config.json', help='配置文件路径')
    parser.add_argument('--method', '-m', choices=['http', 'websocket', 'file', 'console', 'kafka'], 
                       help='导出方法（覆盖配置文件）')
    parser.add_argument('--interval', '-i', type=int, help='导出间隔毫秒（覆盖配置文件）')
    
    args = parser.parse_args()
    
    # 加载配置
    config = load_config(args.config)
    
    # 命令行参数覆盖配置
    if args.method:
        config['export_method'] = args.method
    if args.interval:
        config['export_interval_ms'] = args.interval
    
    print("=" * 60)
    print("无人机位置信息导出器 - 增强版")
    print("=" * 60)
    print(f"MAVLink连接: {config.get('mavlink_connection', DEFAULT_CONFIG['mavlink_connection'])}")
    print(f"导出方法: {config.get('export_method', DEFAULT_CONFIG['export_method'])}")
    print(f"导出间隔: {config.get('export_interval_ms', DEFAULT_CONFIG['export_interval_ms'])}ms")
    print("=" * 60)
    print("按Ctrl+C停止程序")
    print("=" * 60)
    
    exporter = EnhancedVehiclePositionExporter(config)
    exporter.start()


if __name__ == '__main__':
    main()
