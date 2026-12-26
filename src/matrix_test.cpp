#include <Arduino.h>
#include "matrix_test.h"

namespace matrix_test {

const int ROW_PINS[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const int COL_PINS[8] = {10, 11, 12, A0, A1, A2, A3, A4};

// 行が＋側、列が−側
const int ROW_ON = HIGH;
const int ROW_OFF = LOW;
const int COL_ON = LOW;
const int COL_OFF = HIGH;

void setup() {
    for (int i = 0; i < 8; i++) {
        pinMode(ROW_PINS[i], OUTPUT);
        digitalWrite(ROW_PINS[i], ROW_OFF);
        pinMode(COL_PINS[i], OUTPUT);
        digitalWrite(COL_PINS[i], COL_OFF);
    }
}

void loop() {
    for (int y = 0; y < 8; y++) {         // 上から下へ
        for (int x = 0; x < 8; x++) {     // 左から右へ
            int row = 7 - x;
            int col = y;

            digitalWrite(ROW_PINS[row], ROW_ON);   // 1セルだけ点灯
            digitalWrite(COL_PINS[col], COL_ON);
            delay(200);

            digitalWrite(COL_PINS[col], COL_OFF);  // 消灯
            digitalWrite(ROW_PINS[row], ROW_OFF);
            delay(100);
        }
    }
}

}  // namespace matrix_test