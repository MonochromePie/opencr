#include <Dynamixel2Arduino.h>
#include <PID_v2.h>  // Make sure to install this library

// Pin/Serial port definitions for OpenCR board
#define DXL_SERIAL Serial3
#define DEBUG_SERIAL Serial
const int DXL_DIR_PIN = 84;

#define RAD_PER_SEC_TO_RPM (60.0 / (2.0 * M_PI))
#define DEG_TO_RAD (M_PI / 180.0)
#define RAD_TO_DEG (180.0 / M_PI)

// ID of each dynamixel
const uint8_t DXL_ID_FL = 1;
const uint8_t DXL_ID_FR = 2;
const uint8_t DXL_ID_BL = 3;
const uint8_t DXL_ID_BR = 4;
const float DXL_PROTOCOL_VERSION = 2.0;

// --- PID SETUP ---
// Tuning parameters (These may need adjustment based on your robot's weight/speed)
double Kp = 1.5, Ki = 0.1, Kd = 0.05;

// Variables for PID
double targetX = 0, targetY = 0, targetTheta = 0;
double outX = 0, outY = 0, outTheta = 0;

// Dynamixel controller
Dynamixel2Arduino dxl(DXL_SERIAL, DXL_DIR_PIN);
using namespace ControlTableItem;

// Robot Dimensions
float wheel_base = 0.0725;
float track_width = 0.172;
float wheel_radius = 0.030;

const float DIR_FL = 1.0;
const float DIR_FR = 1.0;
const float DIR_BL = 1.0;
const float DIR_BR = 1.0;

// Odometry state
float last_fl_degree = 0.0, last_fr_degree = 0.0, last_bl_degree = 0.0, last_br_degree = 0.0;
float theta = 0.0, pos_x = 0.0, pos_y = 0.0;

/**
 * Basic Mechanum movement using local velocities (O-Pattern)
 */
void move(float velocity, float move_theta_deg, float rotation_omega = 0.0) {
  float move_theta_rad = move_theta_deg * DEG_TO_RAD;

  // Calculate desired linear velocities in X (forward) and Y (left)
  float v_x = velocity * cos(move_theta_rad);
  float v_y = velocity * sin(move_theta_rad);

  // Kinematic constant for rotation
  float lx_ly = (wheel_base / 2.0) + (track_width / 2.0);

  // Inverse Kinematics: Calculate wheel rotational velocities (Radians per second)
  float w_fl = (v_x - v_y - lx_ly * rotation_omega) / wheel_radius;
  float w_fr = (v_x + v_y + lx_ly * rotation_omega) / wheel_radius;
  float w_bl = (v_x + v_y - lx_ly * rotation_omega) / wheel_radius;
  float w_br = (v_x - v_y + lx_ly * rotation_omega) / wheel_radius;

  // Convert Rad/sec to RPM, and apply physical direction multipliers
  float rpm_fl = w_fl * RAD_PER_SEC_TO_RPM * DIR_FL;
  float rpm_fr = w_fr * RAD_PER_SEC_TO_RPM * DIR_FR;
  float rpm_bl = w_bl * RAD_PER_SEC_TO_RPM * DIR_BL;
  float rpm_br = w_br * RAD_PER_SEC_TO_RPM * DIR_BR;

  // Send velocity commands to the Dynamixels
  dxl.setGoalVelocity(DXL_ID_FL, rpm_fl, UNIT_RPM);
  dxl.setGoalVelocity(DXL_ID_FR, rpm_fr, UNIT_RPM);
  dxl.setGoalVelocity(DXL_ID_BL, rpm_bl, UNIT_RPM);
  dxl.setGoalVelocity(DXL_ID_BR, rpm_br, UNIT_RPM);

  Serial.println(rpm_fl);
  Serial.println(rpm_fr);
  Serial.println(rpm_bl);
  Serial.println(rpm_br);
}

void stopRobot() {
  dxl.setGoalVelocity(DXL_ID_FL, 0, UNIT_RPM);
  dxl.setGoalVelocity(DXL_ID_FR, 0, UNIT_RPM);
  dxl.setGoalVelocity(DXL_ID_BL, 0, UNIT_RPM);
  dxl.setGoalVelocity(DXL_ID_BR, 0, UNIT_RPM);
}