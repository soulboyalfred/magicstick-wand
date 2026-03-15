"""
手势数据收集和训练脚本
用于训练自定义手势识别模型
"""

import numpy as np
from sklearn.model_selection import train_test_split
from sklearn.ensemble import RandomForestClassifier
import pickle
import os

GESTURES = ['swipe_up', 'swipe_down', 'circle', 'zigzag', 'shake', 'none']
SAMPLES_PER_GESTURE = 50

def normalize_data(data):
    mean = np.mean(data, axis=0)
    std = np.std(data, axis=0)
    return (data - mean) / (std + 1e-8)

def extract_features(samples):
    features = []
    for sample in samples:
        x, y, z = sample[:, 0], sample[:, 1], sample[:, 2]
        
        feat = [
            np.mean(x), np.std(x), np.max(x), np.min(x),
            np.mean(y), np.std(y), np.max(y), np.min(y),
            np.mean(z), np.std(z), np.max(z), np.min(z),
            np.sum(np.diff(x) > 0),
            np.sum(np.diff(y) > 0),
            np.sum(np.diff(z) > 0),
        ]
        features.append(feat)
    return np.array(features)

def train_model():
    X, y = [], []
    
    data_dir = "gesture_data"
    if not os.path.exists(data_dir):
        print(f"No data found in {data_dir}")
        return
    
    for gesture in GESTURES:
        gesture_file = f"{data_dir}/{gesture}.npy"
        if os.path.exists(gesture_file):
            data = np.load(gesture_file)
            X.extend(data)
            y.extend([GESTURES.index(gesture)] * len(data))
    
    X = np.array(X)
    y = np.array(y)
    
    if len(X) == 0:
        print("No training data found!")
        return
    
    X = normalize_data(X)
    X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2)
    
    model = RandomForestClassifier(n_estimators=100)
    model.fit(X_train, y_train)
    
    accuracy = model.score(X_test, y_test)
    print(f"Model accuracy: {accuracy * 100:.2f}%")
    
    with open('model.pkl', 'wb') as f:
        pickle.dump(model, f)
    print("Model saved to model.pkl")

if __name__ == "__main__":
    train_model()
