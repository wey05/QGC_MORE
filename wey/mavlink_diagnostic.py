#!/usr/bin/env python3
"""
MAVLink连接诊断工具
用于诊断真实无人机连接问题
"""

import sys
import time
from pymavlink import mavutil

def diagnose_mavlink_connection(connection_string):
    """诊断MAVLink连接"""
    print("=" * 60)
    print("MAVLink连接诊断工具")
    print("=" * 60)
    print(f"尝试连接: {connection_string}")
    print("=" * 60)
    
    try:
        print("\n1. 尝试建立连接...")
        mav = mavutil.mavlink_connection(connection_string)
        print("   ✓ 连接对象创建成功")
        
        print("\n2. 等待心跳消息...")
        start_time = time.time()
        heartbeat_received = False
        
        while time.time() - start_time < 10:
            msg = mav.recv_match()
            if msg:
                msg_type = msg.get_type()
                print(f"   ✓ 收到消息: {msg_type}")
                
                if msg_type == 'HEARTBEAT':
                    heartbeat_received = True
                    print(f"   ✓ 心跳消息:")
                    print(f"     - 系统ID: {msg.get_srcSystem()}")
                    print(f"     - 组件ID: {msg.get_srcComponent()}")
                    print(f"     - 类型: {msg.type}")
                    print(f"     - 自动驾驶仪: {msg.autopilot}")
                    print(f"     - 基地模式: {msg.base_mode}")
                    print(f"     - 自定义模式: {msg.custom_mode}")
                    print(f"     - 系统状态: {msg.system_status}")
                    break
            
            time.sleep(0.1)
        
        if not heartbeat_received:
            print("   ✗ 10秒内未收到心跳消息")
            print("\n可能的原因:")
            print("   - 无人机未连接")
            print("   - 连接字符串不正确")
            print("   - 无人机未开机")
            print("   - QGC占用了连接")
            return False
        
        print("\n3. 监听30秒，统计接收到的消息类型...")
        message_stats = {}
        start_time = time.time()
        
        while time.time() - start_time < 30:
            msg = mav.recv_match()
            if msg:
                msg_type = msg.get_type()
                message_stats[msg_type] = message_stats.get(msg_type, 0) + 1
                
                # 显示前10条消息
                if sum(message_stats.values()) <= 10:
                    print(f"   [{sum(message_stats.values())}] {msg_type}")
            
            time.sleep(0.01)
        
        print("\n   消息统计:")
        for msg_type, count in sorted(message_stats.items(), key=lambda x: -x[1]):
            print(f"   - {msg_type}: {count} 条")
        
        print("\n4. 检查关键消息类型...")
        key_messages = ['GLOBAL_POSITION_INT', 'ATTITUDE', 'GPS_RAW_INT', 'GPS_STATUS']
        
        for key_msg in key_messages:
            if key_msg in message_stats:
                print(f"   ✓ {key_msg}: {message_stats[key_msg]} 条")
            else:
                print(f"   ✗ {key_msg}: 未收到")
        
        print("\n5. 诊断结果:")
        if 'GLOBAL_POSITION_INT' in message_stats:
            print("   ✓ 导出器应该能正常工作")
            print("   ✓ 已收到位置信息消息")
            return True
        else:
            print("   ✗ 未收到位置信息消息")
            print("\n   可能的原因:")
            print("   - 无人机未解锁")
            print("   - 无人机未获取GPS定位")
            print("   - 无人机处于待机状态")
            print("   - 需要起飞才能发送位置信息")
            return False
            
    except Exception as e:
        print(f"\n✗ 连接失败: {e}")
        print("\n常见问题:")
        print("   - 连接字符串格式错误")
        print("   - 端口被占用")
        print("   - 权限不足")
        return False

def main():
    """主函数"""
    print("\n请选择连接方式:")
    print("1. UDP输入 (udpin:0.0.0.0:14550) - 用于监听QGC的UDP广播")
    print("2. TCP客户端 (tcp:127.0.0.1:5760) - 用于连接本地MAVLink服务器")
    print("3. 串口 (serial:COM3:57600) - 用于直接连接串口")
    print("4. 自定义连接字符串")
    
    choice = input("\n请输入选项 (1-4): ").strip()
    
    connection_strings = {
        '1': 'udpin:0.0.0.0:14550',
        '2': 'tcp:127.0.0.1:5760',
        '3': 'serial:COM3:57600'
    }
    
    if choice in connection_strings:
        connection_string = connection_strings[choice]
    elif choice == '4':
        connection_string = input("请输入连接字符串: ").strip()
    else:
        print("无效选项")
        return
    
    result = diagnose_mavlink_connection(connection_string)
    
    print("\n" + "=" * 60)
    if result:
        print("诊断完成: 连接正常，可以启动导出器")
    else:
        print("诊断完成: 发现问题，请参考上述建议")
    print("=" * 60)

if __name__ == '__main__':
    main()
