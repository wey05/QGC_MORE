#!/usr/bin/env python3
"""
MAVLink消息模拟器 - 用于测试无人机位置导出器（使用pymavlink库）

使用方法:
    python mavlink_simulator.py

这个脚本会模拟发送MAVLink消息到指定端口，用于测试导出器的功能
"""

import time
import argparse
from datetime import datetime
from pymavlink import mavutil

class MAVLinkSimulator:
    def __init__(self, host='localhost', port=14550, duration=60, interval=0.1):
        self.host = host
        self.port = port
        self.duration = duration
        self.interval = interval
        self.running = False
        self.message_count = 0
        
    def send_messages(self):
        """发送MAVLink消息"""
        # 创建MAVLink连接
        mav = mavutil.mavlink_connection(f'udpout:{self.host}:{self.port}')
        self.running = True
        start_time = time.time()
        
        print(f"开始发送MAVLink测试消息到 {self.host}:{self.port}")
        print(f"持续时间: {self.duration}秒，间隔: {self.interval}秒")
        print("按Ctrl+C停止")
        print("=" * 60)
        
        try:
            while self.running and (time.time() - start_time) < self.duration:
                # 发送GLOBAL_POSITION_INT
                mav.mav.global_position_int_send(
                    int(time.time() * 1000) % 4294967296,  # time_boot_ms
                    int(39.9042 * 1e7),  # lat
                    int(116.4074 * 1e7),  # lon
                    int(100.0 * 1e3),  # alt
                    int(50.0 * 1e3),  # relative_alt
                    500,  # vx
                    300,  # vy
                    100,  # vz
                    18000  # hdg
                )
                self.message_count += 1
                
                # 发送ATTITUDE
                mav.mav.attitude_send(
                    int(time.time() * 1000) % 4294967296,  # time_boot_ms
                    0.1,  # roll
                    0.05,  # pitch
                    3.14,  # yaw
                    0.01,  # rollspeed
                    0.005,  # pitchspeed
                    0.02  # yawspeed
                )
                self.message_count += 1
                
                # 发送GPS_RAW_INT
                mav.mav.gps_raw_int_send(
                    int(time.time() * 1e6) % 4294967296,  # time_usec
                    3,  # fix_type
                    int(39.9042 * 1e7),  # lat
                    int(116.4074 * 1e7),  # lon
                    int(100.0 * 1e3),  # alt
                    150,  # eph
                    200,  # epv
                    500,  # vel
                    1800,  # cog
                    12  # satellites_visible
                )
                self.message_count += 1
                
                # 更新位置信息（模拟移动）
                time.sleep(self.interval)
                
                # 每10秒输出一次统计
                if self.message_count % 100 == 0:
                    elapsed = time.time() - start_time
                    rate = self.message_count / elapsed
                    print(f"已发送 {self.message_count} 条消息，速率: {rate:.1f} 消息/秒")
                    
        except KeyboardInterrupt:
            print("\n用户中断")
        finally:
            mav.close()
            
        elapsed = time.time() - start_time
        print("=" * 60)
        print(f"测试完成")
        print(f"总发送消息数: {self.message_count}")
        print(f"总耗时: {elapsed:.2f}秒")
        print(f"平均速率: {self.message_count / elapsed:.1f} 消息/秒")
    
    def stop(self):
        """停止发送"""
        self.running = False


def main():
    """主函数"""
    parser = argparse.ArgumentParser(description='MAVLink消息模拟器')
    parser.add_argument('--host', '-H', default='localhost', help='目标主机地址')
    parser.add_argument('--port', '-p', type=int, default=14550, help='目标端口')
    parser.add_argument('--duration', '-d', type=int, default=60, help='持续时间（秒）')
    parser.add_argument('--interval', '-i', type=float, default=0.1, help='发送间隔（秒）')
    
    args = parser.parse_args()
    
    print("=" * 60)
    print("MAVLink消息模拟器（使用pymavlink库）")
    print("=" * 60)
    print(f"目标地址: {args.host}:{args.port}")
    print(f"持续时间: {args.duration}秒")
    print(f"发送间隔: {args.interval}秒")
    print("=" * 60)
    
    simulator = MAVLinkSimulator(
        host=args.host,
        port=args.port,
        duration=args.duration,
        interval=args.interval
    )
    
    simulator.send_messages()


if __name__ == '__main__':
    main()
