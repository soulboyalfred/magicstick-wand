"""
Magic Wand Xiaomi Smart Home Integration
将魔杖手势转换为米家设备控制命令
"""

import json
import requests
import hashlib
import time
import os

MI_USER = os.getenv("MI_USER", "your_xiaomi_email")
MI_PASSWORD = os.getenv("MI_PASSWORD", "your_password")
MI_DEVICE_ID = os.getenv("MI_DEVICE_ID", "your_device_id")

MI_API_BASE = "https://api.iot.mi.com"
MI_LOGIN_URL = f"{MI_API_BASE}/v2/user/login"
MI_TOKEN = None

GESTURE_COMMANDS = {
    "swipe_up": "turn_on",
    "swipe_down": "turn_off",
    "circle": "toggle",
    "zigzag": "scene_movie",
    "shake": "brightness_up",
}

def md5(s):
    return hashlib.md5(s.encode()).hexdigest()

def login():
    global MI_TOKEN
    data = {
        "countryCode": "86",
        "password": md5(MI_PASSWORD),
        "user": MI_USER
    }
    resp = requests.post(MI_LOGIN_URL, json=data)
    result = resp.json()
    if result.get("code") == 0:
        MI_TOKEN = result["data"]["token"]
        print("Login successful!")
        return True
    print(f"Login failed: {result}")
    return False

def send_command(command):
    if not MI_TOKEN:
        login()
    
    url = f"{MI_API_BASE}/home/device/send"
    headers = {"Authorization": f"Bearer {MI_TOKEN}"}
    
    payload = {
        "did": MI_DEVICE_ID,
        "siid": 2,
        "aiid": 1,
        "parameters": json.dumps({"did": MI_DEVICE_ID})
    }
    
    if command == "turn_on":
        payload = {"did": MI_DEVICE_ID, "siid": 2, "aiid": 1}
    elif command == "turn_off":
        payload = {"did": MI_DEVICE_ID, "siid": 2, "aiid": 2}
    elif command == "toggle":
        payload = {"did": MI_DEVICE_ID, "siid": 2, "aiid": 2}
    elif command == "brightness_up":
        payload = {"did": MI_DEVICE_ID, "siid": 3, "aiid": 1, "parameters": json.dumps({"value": 100})}
    
    resp = requests.post(url, json=payload, headers=headers)
    print(f"Command {command}: {resp.json()}")

def process_gesture(gesture):
    if gesture in GESTURE_COMMANDS:
        send_command(GESTURE_COMMANDS[gesture])

if __name__ == "__main__":
    login()
