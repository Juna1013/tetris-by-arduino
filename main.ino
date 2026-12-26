const int ROW_PINS[8] = {2, 3, 4, 5, 6, 7, 8, 9};
const int COL_PINS[8] = {10, 11, 12, A0, A1, A2, A3, A4};

// 行が＋側、列が−側
const int ROW_ON = HIGH;
const int ROW_OFF = LOW;
const int COL_ON = LOW;
const int COL_OFF = HIGH;

const int LEFT_BUTTON = A5;
const int RIGHT_BUTTON = 13;

// 見た目の左から3番目と6番目のセルを使う
const int LEFT_ROW = ROW_PINS[7 - 2];
const int RIGHT_ROW = ROW_PINS[7 - 5];

bool leftOn = false;
bool rightOn = false;
int lastLeft = HIGH;
int lastRight = HIGH;

void setup() {
    for (int i = 0; i < 8; i++) {
        pinMode(ROW_PINS[i], OUTPUT);
        digitalWrite(ROW_PINS[i], ROW_OFF);
        pinMode(COL_PINS[i], OUTPUT);
        digitalWrite(COL_PINS[i], COL_OFF);
    }
    pinMode(LEFT_BUTTON, INPUT_PULLUP);
    pinMode(RIGHT_BUTTON, INPUT_PULLUP);

    digitalWrite(COL_PINS[3], COL_ON);  // 上から4番目の並びだけを使う
}

void loop() {
    int left = digitalRead(LEFT_BUTTON);
    int right = digitalRead(RIGHT_BUTTON);

    if (lastLeft == HIGH && left == LOW) {  // 左を押した瞬間
        leftOn = !leftOn;
        digitalWrite(LEFT_ROW, leftOn ? ROW_ON : ROW_OFF);
    }
    if (lastRight == HIGH && right == LOW) {  // 右を押した瞬間
        rightOn = !rightOn;
        digitalWrite(RIGHT_ROW, rightOn ? ROW_ON : ROW_OFF);
    }

    lastLeft = left;
    lastRight = right;
    delay(20);
}