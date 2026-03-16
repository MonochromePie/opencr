void print_imu() {
  float[2] static uint32_t tTime[3];
  static uint32_t imu_time = 0;


  if ((millis() - tTime[0]) >= 500) {
    tTime[0] = millis();

    digitalWrite(led_pin, led_tog);
    led_tog ^= 1;
  }

  tTime[2] = micros();
  if (IMU.update() > 0) imu_time = micros() - tTime[2];



  if ((millis() - tTime[1]) >= 50) {
    tTime[1] = millis();

    //---------- Upwrap yaw -----------
    float delta_yaw = IMU.rpy[2] - last_yaw;

    if (delta_yaw > 180.0)
      delta_yaw = delta_yaw - 360.0;
    if (delta_yaw < -180.0)
      delta_yaw = delta_yaw + 360.0;

    yaw = yaw + delta_yaw;
    last_yaw = IMU.rpy[2];

    //----------------------------------

    Serial.print(imu_time);
    Serial.print(" ");
    Serial.print(IMU.rpy[0]);
    Serial.print(" ");
    Serial.print(IMU.rpy[1]);
    Serial.print(" ");
    Serial.println(IMU.rpy[2]);
  }
}
