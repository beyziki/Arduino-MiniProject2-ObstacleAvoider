# 🤖 Otonom Engel Kaçınan Araç — Mini Proje 2

Arduino Uno R3 + HC-SR04 ultrasonik sensör + L293D motor sürücü kullanılarak geliştirilmiş, sonlu durum makinesi (FSM) mimarisiyle engelleri tespit edip kaçınan otonom araç projesi. Tinkercad simülatöründe test edilmiştir.

## 📸 Simülatör Görüntüleri

| İleri Git | Engel Tespiti | Sağa Dön | Sola Dön |
|-----------|---------------|----------|----------|
| ![](Images/Ekran%20görüntüsü%202026-03-30%20235729.png) | ![](Images/Ekran%20görüntüsü%202026-03-30%20235745.png) | ![](Images/Ekran%20görüntüsü%202026-03-30%20235800.png) | ![](Images/Ekran%20görüntüsü%202026-03-30%20235811.png) |

## 🔧 Donanım

| Bileşen | Detay |
|---------|-------|
| Mikrodenetleyici | Arduino Uno R3 |
| Mesafe Sensörü | HC-SR04 Ultrasonik |
| Motor Sürücü | L293D |
| Motor | 2x DC Motor |
| Simülatör | Tinkercad |

## 📌 Pin Haritası

| Pin | Bileşen | Açıklama |
|-----|---------|----------|
| D9 | HC-SR04 TRIG | Ultrasonik tetik |
| D10 | HC-SR04 ECHO | Ultrasonik yankı |
| D2 | L293D IN1 | Sol motor ileri |
| D3 | L293D IN2 | Sol motor geri |
| D4 | L293D IN3 | Sağ motor ileri |
| D5 | L293D IN4 | Sağ motor geri |
| D6 | L293D ENA | Sol motor hız (PWM) |
| D7 | L293D ENB | Sağ motor hız (PWM) |

## 🧠 Durum Makinesi (FSM)

```
FORWARD → (engel ≤ 20cm) → STOP → BACKWARD → SCAN_RIGHT → SCAN_LEFT
                                                                  ↓
                                          sağ > sol → TURN_RIGHT → FORWARD
                                          sol > sağ → TURN_LEFT  → FORWARD
                                          her yer kapalı → BACKWARD
```

| Durum | Açıklama |
|-------|----------|
| `STATE_FORWARD` | İleri git |
| `STATE_STOP` | Dur (200ms) |
| `STATE_BACKWARD` | Geri git (400ms) |
| `STATE_SCAN_RIGHT` | Sağa bak, mesafe ölç |
| `STATE_SCAN_LEFT` | Sola bak, mesafe ölç |
| `STATE_TURN_RIGHT` | Sağa dön (400ms) |
| `STATE_TURN_LEFT` | Sola dön (400ms) |

## ⚙️ Hız Ayarları

| Parametre | Değer |
|-----------|-------|
| İleri hız | 200 / 255 PWM |
| Geri hız | 170 / 255 PWM |
| Dönüş hızı | 185 / 255 PWM |
| Engel mesafesi | 20 cm |
| Güvenli mesafe | 25 cm |

## 💻 Kaynak Kod

```cpp
#define trigPin 9
#define echoPin 10
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5
#define ENA 6
#define ENB 7

#define OBSTACLE_DIST  20
#define CLEAR_DIST     25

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

void loop() {
  int frontDist = getDistance();
  if (currentState == STATE_FORWARD) {
    forward();
    if (frontDist <= OBSTACLE_DIST)
      changeState(STATE_STOP, 200);
  }
  // ... diğer durumlar
}
```

## 📊 Serial Monitor Çıktısı

```
=== PROJECT 2 ENHANCED START ===
Mesafe: 77 cm | State: FORWARD
Mesafe: 14 cm | State: STOP
Mesafe: 3 cm  | State: BACKWARD
Mesafe: 332 cm | State: SCAN_RIGHT
  -> Sag mesafe: 332
  -> Sol mesafe: 6
  => KARAR: SAGA DON
Mesafe: 6 cm  | State: TURN_RIGHT
Mesafe: 332 cm | State: FORWARD
```

## 📁 Dosyalar

| Dosya | Açıklama |
|-------|----------|
| `mini_project-2/mini_project-2.ino` | Arduino kaynak kodu |
| `Images/` | Tinkercad simülatör ekran görüntüleri |
| `Images/Embedded_MiniProject2-1.mp4` | Demo video |
| `2211051049_Erdem_Proejct2.docx` | Proje raporu |

## 📚 Ders Bilgisi
**EE304 — Embedded Systems  |  Mini Proje 2**

## 👩‍💻 Geliştirici
**Beyza Erdem** — 2211051049
