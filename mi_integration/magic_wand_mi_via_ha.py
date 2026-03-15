"""
Magic Wand Xiaomi Integration via Home Assistant
通过Home Assistant的米家集成来控制设备
这样可以利用HA的MIoT协议支持
"""

import json
import paho.mqtt.client as mqtt

HA_MQTT_BROKER = "192.168.1.x"
HA_MQTT_PORT = 1883
HA_MQTT_USER = "your_ha_user"
HA_MQTT_PASS = "your_ha_password"

WAND_TOPIC = "magic_wand/gesture"
HA_COMMAND_TOPIC = "homeassistant/switch/xiaomi_light/command"

GESTURE_COMMANDS = {
    "swipe_up": "ON",
    "swipe_down": "OFF",
    "circle": "TOGGLE",
    "zigzag": "scene_movie",
    "shake": "brightness_increase",
}

def on_connect(client, userdata, flags, rc):
    print(f"Connected to HA MQTT: {rc}")
    client.subscribe(WAND_TOPIC)

def on_message(client, userdata, msg):
    try:
        payload = json.loads(msg.payload.decode())
        gesture = payload.get("gesture", "")
        
        if gesture in GESTURE_COMMANDS:
            command = GESTURE_COMMANDS[gesture]
            client.publish(HA_COMMAND_TOPIC, command)
            print(f"Gesture: {gesture} -> Command: {command}")
    except Exception as e:
        print(f"Error: {e}")

def main():
    client = mqtt.Client()
    client.username_pw_set(HA_MQTT_USER, HA_MQTT_PASS)
    client.on_connect = on_connect
    client.on_message = on_message
    
    client.connect(HA_MQTT_BROKER, HA_MQTT_PORT, 60)
    client.loop_forever()

if __name__ == "__main__":
    main()
