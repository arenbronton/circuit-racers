#include <RCSwitch.h>
RCSwitch rc_switch = RCSwitch();

// left motors
#define MOTOR_LB A2
#define MOTOR_LF A3
// right motors
#define MOTOR_RB A4
#define MOTOR_RF A5

int motor_pins[] = {A2, A3, A4, A5};

// tape sensor
#define IR_SENSOR A1
// debounce clock
#define DEBOUNCE_INTERVAL 250 // (ms)
bool debounce = false;
unsigned long previous_clock_time = 0; // (ms)

// distance sensor
#define SONIC_SENSOR_TRIGGER 9
#define SONIC_SENSOR_ECHO 10

// turning logic
enum TurnAttempt {LEFT, RIGHT};
TurnAttempt last_turn_attempt = NULL;

void setup() {
  pinMode(MOTOR_LB, OUTPUT);
  pinMode(MOTOR_LF, OUTPUT);
  pinMode(MOTOR_RB, OUTPUT);
  pinMode(MOTOR_RF, OUTPUT);

  pinMode(SONIC_SENSOR_ECHO, INPUT);
  pinMode(SONIC_SENSOR_TRIGGER, OUTPUT);

  pinMode(IR_SENSOR, INPUT);
  Serial.begin(9600);
  rc_switch.enableReceive(0); 
}

void loop() {
  // clock
  if (millis() - previous_clock_time > DEBOUNCE_INTERVAL) {
    previous_clock_time += DEBOUNCE_INTERVAL;
    debounce = false;
  }

  digitalWrite(SONIC_SENSOR_TRIGGER, LOW);
  delayMicroseconds(2);
  digitalWrite(SONIC_SENSOR_TRIGGER, HIGH);
  digitalWrite(SONIC_SENSOR_TRIGGER, LOW);
  delayMicroseconds(10);
  float sonic_sensor_state = digitalRead(SONIC_SENSOR_ECHO);

  float duration = pulseIn(SONIC_SENSOR_ECHO, HIGH);
  float distance = (duration * 0.0331) / 2.0;
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (confirm_track()) {
    move_forward();

    if (distance <= 15.0) stop();
  } else {
    // if (!debounce) {
    //   if (last_turn_attempt == NULL) {
    //     turn_left();
    //     last_turn_attempt = LEFT;
    //   }

    //   if (last_turn_attempt == LEFT) {
    //     turn_right();
    //     last_turn_attempt = RIGHT;
    //   } else {
    //     turn_left();
    //     last_turn_attempt = LEFT;
    //   }
    // }
    stop();
  }
}

bool confirm_track() {
  int sensorState = digitalRead(IR_SENSOR);
  return sensorState == LOW ? true : false;
}

void move_forward() {
  for (int i = 0; i < sizeof(motor_pins) / sizeof(motor_pins[0]); i++) {
    digitalWrite(motor_pins[i], HIGH);
  }
}

void turn_left() {
  digitalWrite(MOTOR_RB, LOW);
  digitalWrite(MOTOR_RF, LOW);
  digitalWrite(MOTOR_LB, HIGH);
  digitalWrite(MOTOR_LF, HIGH);
  debounce = true;
}

void turn_right() {
  digitalWrite(MOTOR_RB, HIGH);
  digitalWrite(MOTOR_RF, HIGH);
  digitalWrite(MOTOR_LB, LOW);
  digitalWrite(MOTOR_LF, LOW);
  debounce = true;
}

void stop() {
  digitalWrite(MOTOR_RB, LOW);
  digitalWrite(MOTOR_RF, LOW);
  digitalWrite(MOTOR_LB, LOW);
  digitalWrite(MOTOR_LF, LOW);
}
