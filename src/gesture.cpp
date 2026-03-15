#include "gesture.h"
#include <math.h>

float calculateDTW(const float* s1, const float* s2, int n1, int n2) {
  float dtw[n1 + 1][n2 + 1];
  
  for (int i = 0; i <= n1; i++) {
    for (int j = 0; j <= n2; j++) {
      dtw[i][j] = INFINITY;
    }
  }
  dtw[0][0] = 0;
  
  for (int i = 1; i <= n1; i++) {
    for (int j = 1; j <= n2; j++) {
      float cost = fabs(s1[i - 1] - s2[j - 1]);
      dtw[i][j] = cost + min(min(dtw[i - 1][j], dtw[i][j - 1]), dtw[i - 1][j - 1]);
    }
  }
  
  return dtw[n1][n2];
}

float getMagnitude(float x, float y, float z) {
  return sqrt(x * x + y * y + z * z);
}

bool isSwipeUp(const GestureData& data) {
  if (data.count < 5) return false;
  
  float startY = data.y[0];
  float endY = data.y[data.count - 1];
  float deltaY = endY - startY;
  
  return deltaY > 10.0;
}

bool isSwipeDown(const GestureData& data) {
  if (data.count < 5) return false;
  
  float startY = data.y[0];
  float endY = data.y[data.count - 1];
  float deltaY = endY - startY;
  
  return deltaY < -10.0;
}

bool isCircle(const GestureData& data) {
  if (data.count < 10) return false;
  
  int crossings = 0;
  float prevX = data.x[0];
  
  for (int i = 1; i < data.count; i++) {
    if ((prevX < 0 && data.x[i] >= 0) || (prevX >= 0 && data.x[i] < 0)) {
      crossings++;
    }
    prevX = data.x[i];
  }
  
  return crossings >= 2;
}

bool isZigzag(const GestureData& data) {
  if (data.count < 10) return false;
  
  int directionChanges = 0;
  float prevDx = data.x[1] - data.x[0];
  
  for (int i = 2; i < data.count; i++) {
    float dx = data.x[i] - data.x[i - 1];
    if ((prevDx > 0 && dx < 0) || (prevDx < 0 && dx > 0)) {
      directionChanges++;
    }
    prevDx = dx;
  }
  
  return directionChanges >= 3;
}

int recognizeGesture(const GestureData& data) {
  if (isSwipeUp(data)) return 1;
  if (isSwipeDown(data)) return 2;
  if (isCircle(data)) return 3;
  if (isZigzag(data)) return 4;
  return 0;
}
