#include <Arduino.h>

// ⚙️ Configuration
const int FORCE_PIN = A0;        // Chân đọc cảm biến lực
const int SMOOTH_WINDOW = 5;     // Kích thước trung bình trượt
const int SAMPLE_DELAY = 50;     // ms giữa 2 lần đọc
const float SENSOR_MIN = 0.0;    // giá trị lực min
const float SENSOR_MAX = 1023.0; // giá trị lực max (10-bit ADC)
const float ANGLE_MIN = 0.0;     // độ mở nhỏ nhất (đóng)
const float ANGLE_MAX = 90.0;    // độ mở lớn nhất (mở hoàn toàn)

float previousAngle = 0.0;
unsigned long previousTime = 0;
float angleBuffer[SMOOTH_WINDOW];
int bufferIndex = 0;

void setup() {
  Serial.begin(115200);
  delay(2000); // chờ serial ổn định
  Serial.println("EEG / Force Sensor Test Start...");
}

void loop() {
  // Đọc giá trị cảm biến
  int sensorValue = analogRead(FORCE_PIN);

  // Quy đổi sang góc ước lượng (0–90°)
  float angle = map(sensorValue, SENSOR_MIN, SENSOR_MAX, ANGLE_MAX, ANGLE_MIN);

  // Lưu vào buffer để làm mượt
  angleBuffer[bufferIndex] = angle;
  bufferIndex = (bufferIndex + 1) % SMOOTH_WINDOW;

  // Tính trung bình trượt
  float smoothedAngle = 0;
  for (int i = 0; i < SMOOTH_WINDOW; i++) {
    smoothedAngle += angleBuffer[i];
  }
  smoothedAngle /= SMOOTH_WINDOW;

  // Tính tốc độ (°/s)
  unsigned long currentTime = millis();
  float deltaTime = (currentTime - previousTime) / 1000.0;
  float deltaAngle = smoothedAngle - previousAngle;
  float speed = 0.0;
  if (deltaTime > 0) speed = abs(deltaAngle / deltaTime);

  // Gửi dữ liệu qua Serial
  Serial.print("Angle | Angle=");
  Serial.print(smoothedAngle, 1);
  Serial.print("° | speed=");
  Serial.print(speed, 1);
  Serial.println("°/s");

  // Cập nhật biến
  previousAngle = smoothedAngle;
  previousTime = currentTime;

  delay(SAMPLE_DELAY);
}
