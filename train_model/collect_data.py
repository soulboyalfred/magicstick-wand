"""
手势数据收集脚本
用于从串口收集手势数据并保存为训练数据
"""

import os
import time
import serial
import json

GESTURES = ['swipe_up', 'swipe_down', 'circle', 'zigzag', 'shake', 'none']
SAMPLES_PER_GESTURE = 30
DATA_DIR = "gesture_data"

def ensure_dir():
    if not os.path.exists(DATA_DIR):
        os.makedirs(DATA_DIR)

def collect_gesture(gesture_name, ser):
    print(f"\n=== 收集手势: {gesture_name} ===")
    print("准备... (3秒后开始)")
    time.sleep(3)
    
    samples = []
    while len(samples) < SAMPLES_PER_GESTURE:
        if ser.in_waiting:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if "Accel" in line:
                try:
                    parts = line.split()
                    for p in parts:
                        if p.startswith('X='):
                            x = float(p[2:])
                        elif p.startswith('Y='):
                            y = float(p[2:])
                        elif p.startswith('Z='):
                            z = float(p[2:])
                    samples.append([x, y, z])
                    print(f"收集: {len(samples)}/{SAMPLES_PER_GESTURE}", end='\r')
                except:
                    pass
    
    print(f"\n完成! 收集了 {len(samples)} 个样本")
    return samples

def main():
    ensure_dir()
    
    port = input("请输入串口名称 (如 COM3): ").strip()
    baudrate = 115200
    
    try:
        ser = serial.Serial(port, baudrate, timeout=1)
        time.sleep(2)
        print(f"已连接到 {port}")
    except Exception as e:
        print(f"无法连接: {e}")
        return
    
    for gesture in GESTURES:
        input(f"\n准备收集 '{gesture}'，按回车继续...")
        samples = collect_gesture(gesture, ser)
        
        file_path = f"{DATA_DIR}/{gesture}.npy"
        import numpy as np
        np.save(file_path, np.array(samples))
        print(f"已保存到 {file_path}")
    
    ser.close()
    print("\n所有手势数据收集完成!")
    print(f"数据保存在 {DATA_DIR}/ 目录")

if __name__ == "__main__":
    main()
