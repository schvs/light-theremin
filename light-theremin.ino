#define BUZZER_PIN    9   // Пин пассивного пьезозуммера (через резистор 220-470 Ом)
#define LDR_PIN       A0  // Пин фоторезистора

// Настройки калибровки под освещение (от 0 до 1023)
#define DARK_LIMIT    360 // Порог тишины: ниже этого значения звук выключается
#define LIGHT_MIN     400 // Минимальный уровень света
#define LIGHT_MAX     700 // Максимальный уровень света

// 14 нот тональности До-мажор (2 средние октавы — оптимально для пьезопищалки)
int scale[] = {
  262, 294, 330, 349, 392, 440, 494, // 1-я октава: До, Ре, Ми, Фа, Соль, Ля, Си
  523, 587, 659, 698, 784, 880, 988  // 2-я октава: До, Ре, Ми, Фа, Соль, Ля, Си
};

const int totalNotes = sizeof(scale) / sizeof(scale[0]);
int lastFrequency = 0; // Запоминаем текущую играющую ноту

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  int val = analogRead(LDR_PIN);

  // ОТСЕЧКА ТЕМНОТЫ: выключаем звук, если датчик закрыт
  if (val < DARK_LIMIT) {
    if (lastFrequency != 0) {
      noTone(BUZZER_PIN);
      lastFrequency = 0;
    }
  } else {
    int constrainedVal = constrain(val, LIGHT_MIN, LIGHT_MAX);
    int noteIndex = map(constrainedVal, LIGHT_MIN, LIGHT_MAX, 0, totalNotes - 1);
    int frequency = scale[noteIndex];

    // Меняем тон ТОЛЬКО если рука переместилась на другую ноту (убирает треск)
    if (frequency != lastFrequency) {
      tone(BUZZER_PIN, frequency);
      lastFrequency = frequency;
    }
  }

  delay(20); // Небольшая задержка для защиты от дребезга на границе двух нот
}
