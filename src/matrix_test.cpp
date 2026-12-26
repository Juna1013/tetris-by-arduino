#include <Arduino.h>
#include "matrix_test.h"

namespace matrix_test {

const int ROW_PINS[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const int COL_PINS[8] = {10, 11, 12, A0, A1, A2, A3, A4};

void setup() {
    for (int i = 0; i < 8; i++) {
        pinMode(ROW_PINS[i], OUTPUT);
        digitalWrite(ROW_PINS[i], HIGH);  // 行はHIGHで消灯
        pinMode(COL_PINS[i], OUTPUT);
        digitalWrite(COL_PINS[i], LOW);   // 列はLOWで消灯
    }
}

void loop() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            digitalWrite(ROW_PINS[row], LOW);
            digitalWrite(COL_PINS[col], HIGH);
            delay(100);
            digitalWrite(COL_PINS[col], LOW);
            digitalWrite(ROW_PINS[row], HIGH);
        }
    }
}

}  // namespace matrix_test
