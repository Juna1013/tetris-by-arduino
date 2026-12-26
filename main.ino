const int BUTTON_PIN = A5;
const int LED_PIN = 13;

bool ledOn = false;
int lastState = HIGH;

void setup() {
    pinMode(BUTTON_PIN, INPUT_PULLUP); // 押していない間はHIGHになる
    pinMode(LED_PIN, OUTPUT);
}

void loop() {
    int state = digitalRead(BUTTON_PIN);

    if (lastState == HIGH && state == LOW) { // 押した瞬間だけ実行
        ledOn = !ledOn;
        digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    }

    lastState = state;
    delay(20);
}