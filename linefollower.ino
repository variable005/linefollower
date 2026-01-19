// Motor driver pin assignments
int mr1 = 8;    // Right motor direction pin 1
int mr2 = 9;    // Right motor direction pin 2
int ml1 = 10;   // Left motor direction pin 1
int ml2 = 11;   // Left motor direction pin 2

// Line sensor pin assignments (digital)
int sr = 6;     // Right line sensor input
int sl = 7;     // Left line sensor input

// Sensor value storage
int svr = 0;    // Right sensor state (LOW = black line)
int svl = 0;    // Left sensor state (LOW = black line)

// Optional status LED
int led = 13;   

// Motor PWM enable pins
int enr = 3;    // Right motor PWM (enable)
int enl = 5;    // Left motor PWM (enable)

// Speed configuration
int vspeed = 100;   // Forward driving speed (PWM 0-255)
int tspeed = 255;   // Turning speed (PWM 0-255)
int tdelay = 20;    // Turn correction duration in ms

void setup()
{
  // Set motor driver pins as outputs
  pinMode(mr1, OUTPUT);
  pinMode(mr2, OUTPUT);
  pinMode(ml1, OUTPUT);
  pinMode(ml2, OUTPUT);

  // Set LED pin as output
  pinMode(led, OUTPUT);

  // Set line sensor pins as inputs
  pinMode(sr, INPUT);
  pinMode(sl, INPUT);

  // Startup delay before running (optional)
  delay(5000);
}

void loop()
{
  // Read current sensor states
  svr = digitalRead(sr);
  svl = digitalRead(sl);

  // Both sensors on black line => go forward
  if (svl == LOW && svr == LOW)
  {
    forward();
  }

  // Left off line, right on line => turn left
  if (svl == HIGH && svr == LOW)
  {
    left();
  }

  // Right off line, left on line => turn right
  if (svl == LOW && svr == HIGH)
  {
    right();
  }

  // Both off line => stop
  if (svl == HIGH && svr == HIGH)
  {
    stop();
  }
}

// Drive both motors forward
void forward()
{
  digitalWrite(mr1, HIGH);
  digitalWrite(mr2, LOW);
  digitalWrite(ml1, HIGH);
  digitalWrite(ml2, LOW);
  analogWrite(enr, vspeed);
  analogWrite(enl, vspeed);
}

// Drive both motors backward (not used in main logic)
void backward()
{
  digitalWrite(mr1, LOW);
  digitalWrite(mr2, HIGH);
  digitalWrite(ml1, LOW);
  digitalWrite(ml2, HIGH);
  analogWrite(enr, vspeed);
  analogWrite(enl, vspeed);
}

// Rotate robot to the right
void right()
{
  digitalWrite(mr1, LOW);
  digitalWrite(mr2, HIGH);
  digitalWrite(ml1, HIGH);
  digitalWrite(ml2, LOW);
  analogWrite(enr, tspeed);
  analogWrite(enl, tspeed);
  delay(tdelay);
}

// Rotate robot to the left
void left()
{
  digitalWrite(mr1, HIGH);
  digitalWrite(mr2, LOW);
  digitalWrite(ml1, LOW);
  digitalWrite(ml2, HIGH);
  analogWrite(enr, tspeed);
  analogWrite(enl, tspeed);
  delay(tdelay);
}

// Stop all motor output
void stop()
{
  analogWrite(enr, 0);
  analogWrite(enl, 0);
}
