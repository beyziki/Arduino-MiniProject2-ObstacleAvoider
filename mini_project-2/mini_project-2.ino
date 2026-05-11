// ---------- PIN TANIMLARI ----------
#define trigPin 9
#define echoPin 10

#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5
#define ENA 6
#define ENB 7

// ---------- HIZ AYARLARI ----------
#define SPEED_FORWARD  200
#define SPEED_BACKWARD 170
#define SPEED_TURN     185

// ---------- MESAFE EŞİĞİ ----------
#define OBSTACLE_DIST  20
#define CLEAR_DIST     25

// ---------- STATE TANIMLARI (enum yerine int) ----------
#define STATE_FORWARD      0
#define STATE_STOP         1
#define STATE_BACKWARD     2
#define STATE_SCAN_RIGHT   3
#define STATE_SCAN_LEFT    4
#define STATE_TURN_RIGHT   5
#define STATE_TURN_LEFT    6

int currentState = STATE_FORWARD;

// ---------- millis() ZAMANLAYICI ----------
unsigned long stateStartTime = 0;
unsigned long stateDuration  = 0;

// ---------- SCAN SONUÇLARI ----------
int distRight = 0;
int distLeft  = 0;

// ============================================================
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  Serial.begin(9600);
  Serial.println("=== PROJECT 2 ENHANCED START ===");
}

// ============================================================
// MESAFE ÖLÇÜM
// ============================================================
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long dur = pulseIn(echoPin, HIGH, 30000);
  if (dur == 0) return 999;
  return dur * 0.034 / 2;
}

// ============================================================
// MOTOR FONKSİYONLARI
// ============================================================
void forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, SPEED_FORWARD);
  analogWrite(ENB, SPEED_FORWARD);
}

void backward() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, SPEED_BACKWARD);
  analogWrite(ENB, SPEED_BACKWARD);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, SPEED_TURN);
  analogWrite(ENB, SPEED_TURN);
}

void turnLeft() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, SPEED_TURN);
  analogWrite(ENB, SPEED_TURN);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ============================================================
// STATE YARDIMCILARI
// ============================================================
void changeState(int newState, unsigned long duration_ms) {
  currentState   = newState;
  stateStartTime = millis();
  stateDuration  = duration_ms;
}

bool stateTimerDone() {
  return (millis() - stateStartTime >= stateDuration);
}

// ============================================================
// LOOP
// ============================================================
void loop() {
  int frontDist = getDistance();

  Serial.print("Mesafe: "); Serial.print(frontDist);
  Serial.print(" cm | State: ");

  if (currentState == STATE_FORWARD) {
    Serial.println("FORWARD");
    forward();
    if (frontDist <= OBSTACLE_DIST) {
      changeState(STATE_STOP, 200);
    }
  }

  else if (currentState == STATE_STOP) {
    Serial.println("STOP");
    stopMotors();
    if (stateTimerDone()) {
      changeState(STATE_BACKWARD, 400);
    }
  }

  else if (currentState == STATE_BACKWARD) {
    Serial.println("BACKWARD");
    backward();
    if (stateTimerDone()) {
      changeState(STATE_SCAN_RIGHT, 300);
    }
  }

  else if (currentState == STATE_SCAN_RIGHT) {
    Serial.println("SCAN_RIGHT");
    stopMotors();
    turnRight();
    delay(250);
    stopMotors();
    distRight = getDistance();
    Serial.print("  -> Sag mesafe: "); Serial.println(distRight);
    changeState(STATE_SCAN_LEFT, 300);
  }

  else if (currentState == STATE_SCAN_LEFT) {
    Serial.println("SCAN_LEFT");
    stopMotors();
    turnLeft();
    delay(500);
    stopMotors();
    distLeft = getDistance();
    Serial.print("  -> Sol mesafe: "); Serial.println(distLeft);

    if (distRight >= distLeft && distRight > CLEAR_DIST) {
      Serial.println("  => KARAR: SAGA DON");
      turnRight();
      delay(250);
      stopMotors();
      changeState(STATE_TURN_RIGHT, 400);
    } else if (distLeft > CLEAR_DIST) {
      Serial.println("  => KARAR: SOLA DON");
      changeState(STATE_TURN_LEFT, 400);
    } else {
      Serial.println("  => KARAR: HER YER KAPALI, GERI GIT");
      changeState(STATE_BACKWARD, 600);
    }
  }

  else if (currentState == STATE_TURN_RIGHT) {
    Serial.println("TURN_RIGHT");
    turnRight();
    if (stateTimerDone()) {
      changeState(STATE_FORWARD, 0);
    }
  }

  else if (currentState == STATE_TURN_LEFT) {
    Serial.println("TURN_LEFT");
    turnLeft();
    if (stateTimerDone()) {
      changeState(STATE_FORWARD, 0);
    }
  }

  delay(50);
}
