
// Function prototype
void move(float velocity, float move_theta_deg, float rotation_omega);
void stopRobot();
double timer1;

float wrap(float value, float min, float max) {
  float range = max - min;
  if (range <= 0) return min;  // Safety check for invalid ranges

  float result = fmod(value - min, range);

  // If result is negative, wrap it around to the positive side
  if (result < 0) {
    result += range;
  }

  return result + min;
}

float clamp(float value, float min, float max) {
  return max(min(value, max), min);
}

void setup() {
  Serial.begin(115200);
  init_imu();
  reset_imu();
  initialize_motors();
  timer1 = millis();
}


void loop() {
  float velocity = 0.05;
  float distance = 2.0;
  // float duration = distance / velocity * 1000;

  ///////////////////test/////////////////
  // double timer1 = millis();
  // while (true){
  //   update_imu();
  //   if (millis() - timer1 < 5000){
  //     move(0, 0, 0.5);
  //   } else {
  //     move(0.05, 30, 0);
  //   }
  // }
  ///////////////////test/////////////////


  ///////////////////Move and Rotate/////////////////
  // while (true) {

  //   update_imu();
  //   float yaw = get_yaw();
  //   Serial.println(yaw);
  //   if (yaw < -90) {
  //     break;
  //   }
  //   move(0.05, 90-yaw, (180.0 / duration) * 8 * M_PI);
  // }
  ///////////////////Move and Rotate/////////////////

  ///////////////////Triangle/////////////////
  double timer = millis();
  double velo = 0.05;
  double duration = 1.0 / velo * 1000;

  int state = 1;

  float speed = 0.05;
  float direction = 0;
  float heading = 0;

  while (true) {
    update_imu();
    float yaw = get_yaw();
    // Serial.println(yaw);

    float heading_error = wrap(heading - yaw, -180, 180);
    // Serial.println(heading_error);

    // Serial.print("State: ");
    // Serial.print(state);
    // Serial.print(", ");
    // Serial.print("duration: ");
    // Serial.println(duration);

    switch (state) {
      case 1:
        if (millis() - timer > 20000) {
          state = 2;
          timer = millis();
        } else {
          speed = 0.05;
          direction = 0;
          heading = 0;
        }
        break;

      case 2:
        if (millis() - timer > 3000) {
          state = 3;
          timer = millis();
        } else {
          speed = 0.0;
          direction = 0;
          heading = -135;
        }
        break;

      case 3:
        if (millis() - timer > 20000 * 1.414) {
          state = 4;
          timer = millis();
        } else {
          speed = 0.05;
          direction = 0;
          heading = -135;
        }
        break;

      case 4:
        if (millis() - timer > 3000) {
          state = 5;
          timer = millis();
        } else {
          speed = 0.0;
          direction = 0;
          heading = 90;
        }
        break;

      case 5:
        if (millis() - timer > 20000) {
          state = 6;
          timer = millis();
        } else {
          speed = 0.05;
          direction = 0;
          heading = 90;
        }
        break;

      case 6:
        if (millis() - timer > 3000) {
          state = 1;
          timer = millis();
        } else {
          speed = 0.0;
          direction = 0;
          heading = 0;
        }
        break;
    }
    move(speed, direction, clamp(heading_error * 0.05, -1, 1));
  }
  ///////////////////Triangle/////////////////
  stopRobot();
}