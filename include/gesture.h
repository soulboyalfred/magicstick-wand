#ifndef GESTURE_H
#define GESTURE_H

#include <Arduino.h>

struct GestureData {
  float x[50];
  float y[50];
  float z[50];
  int count;
  unsigned long timestamp;
};

float calculateDTW(const float* s1, const float* s2, int n1, int n2);
int recognizeGesture(const GestureData& data);
bool isSwipeUp(const GestureData& data);
bool isSwipeDown(const GestureData& data);
bool isCircle(const GestureData& data);
bool isZigzag(const GestureData& data);

#endif
