#include <U8g2lib.h>
#include <Wire.h>

#include "nulllab_motor_driver.h"
#include "servo.h"

namespace {
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

em::Servo g_servo_0(10);
em::Servo g_servo_1(17);
em::Servo g_servo_2(16);
em::Servo g_servo_3(15);

unsigned long g_count = 0;
unsigned long g_lastUpdate = 0;
const unsigned long g_interval = 1000;

unsigned long g_lastMove = 0;
const unsigned long kMoveInterval = 1000;
const uint32_t kMaxPwmDuty = 1023;
bool g_forward = true;

constexpr uint32_t kPPR = 12;
constexpr uint32_t kReductionRation = 90;

constexpr gpio_num_t kMotor0PinPos = GPIO_NUM_42;
constexpr gpio_num_t kMotor0PinNeg = GPIO_NUM_41;

constexpr gpio_num_t kMotor1PinPos = GPIO_NUM_1;
constexpr gpio_num_t kMotor1PinNeg = GPIO_NUM_2;

constexpr gpio_num_t kMotor2PinPos = GPIO_NUM_45;
constexpr gpio_num_t kMotor2PinNeg = GPIO_NUM_48;

constexpr gpio_num_t kMotor3PinPos = GPIO_NUM_18;
constexpr gpio_num_t kMotor3PinNeg = GPIO_NUM_21;

nulllab::Motor g_motor_0(  // M0
    kMotor0PinPos,         // The pin number of the motor's positive pole.
    kMotor0PinNeg          // The pin number of the motor's negative pole.
);

nulllab::Motor g_motor_1(  // M1
    kMotor1PinPos,         // The pin number of the motor's positive pole.
    kMotor1PinNeg          // The pin number of the motor's negative pole.
);

nulllab::Motor g_motor_2(  // M2
    kMotor2PinPos,         // The pin number of the motor's positive pole.
    kMotor2PinNeg          // The pin number of the motor's negative pole.
);

nulllab::Motor g_motor_3(  // M3
    kMotor3PinPos,         // The pin number of the motor's positive pole.
    kMotor3PinNeg          // The pin number of the motor's negative pole.
);

void page1() {
  u8g2.setFont(u8g2_font_timR12_tf);
  u8g2.setFontPosTop();
  u8g2.setCursor(0, 20);
  u8g2.print("count: ");
  u8g2.print(g_count);
}

}  // namespace

void setup() {
  Serial.begin(115200);
  Serial.printf("setting up\n");
  printf("ESP_ARDUINO_VERSION: %d.%d.%d\n", ESP_ARDUINO_VERSION_MAJOR, ESP_ARDUINO_VERSION_MINOR, ESP_ARDUINO_VERSION_PATCH);

  g_motor_0.Init();
  g_motor_1.Init();
  g_motor_2.Init();
  g_motor_3.Init();

  g_servo_0.Init();
  g_servo_1.Init();
  g_servo_2.Init();
  g_servo_3.Init();

  g_servo_0.Write(0);
  g_servo_1.Write(0);
  g_servo_2.Write(0);
  g_servo_3.Write(0);

  u8g2.setI2CAddress(0x3C * 2);
  u8g2.begin();
  u8g2.enableUTF8Print();

  Serial.printf("setup completed\n");
}

void loop() {
  unsigned long now = millis();

  if (now - g_lastMove >= kMoveInterval) {
    g_lastMove = now;
    g_forward = !g_forward;
    int32_t duty = g_forward ? kMaxPwmDuty : -kMaxPwmDuty;
    uint32_t angle = g_forward ? 0 : 180;

    g_motor_0.RunPwmDuty(duty);
    g_motor_1.RunPwmDuty(duty);
    g_motor_2.RunPwmDuty(duty);
    g_motor_3.RunPwmDuty(duty);

    g_servo_0.Write(angle);
    g_servo_1.Write(angle);
    g_servo_2.Write(angle);
    g_servo_3.Write(angle);
  }

  if (now - g_lastUpdate >= g_interval) {
    g_lastUpdate = now;
    g_count++;
  }

  u8g2.firstPage();
  do {
    page1();
  } while (u8g2.nextPage());
}