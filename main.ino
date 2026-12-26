const int SIZE = 8;

// 見た目の左からx番目は ROW_PINS[7 - x]、上からy番目は COL_PINS[y] に対応する
const int ROW_PINS[SIZE] = {2, 3, 4, 5, 6, 7, 8, 9};
const int COL_PINS[SIZE] = {10, 11, 12, A0, A1, A2, A3, A4};

// 行が＋側、列が−側
const int ROW_ON = HIGH;
const int ROW_OFF = LOW;
const int COL_ON = LOW;
const int COL_OFF = HIGH;

// スイッチ（0番が左、1番が右）
const int LEFT = 0;
const int RIGHT = 1;
const int BUTTON_PINS[2] = {A5, 13};
const unsigned long DEBOUNCE_TIME = 20;

const unsigned long FALL_INTERVAL = 1000;
const int START_X = 3;

bool board[SIZE][SIZE];   // 着地したブロック
bool screen[SIZE][SIZE];  // LEDに表示する内容

int x = START_X;
int y = 0;
unsigned long lastFall = 0;

int buttonState[2] = {HIGH, HIGH};
unsigned long buttonChanged[2] = {0, 0};
bool buttonPressed[2] = {false, false};

// スイッチを読み取り、押された瞬間を記録する
void updateButtons() {
    for (int i = 0; i < 2; i++) {
        int state = digitalRead(BUTTON_PINS[i]);
        if (state != buttonState[i] && millis() - buttonChanged[i] >= DEBOUNCE_TIME) {
            buttonState[i] = state;
            buttonChanged[i] = millis();
            if (state == LOW) {
                buttonPressed[i] = true;
            }
        }
    }
}

// 前回の確認以降に押されたかを返す（micro:bitのwas_pressed()に相当）
bool wasPressed(int button) {
    bool pressed = buttonPressed[button];
    buttonPressed[button] = false;
    return pressed;
}

// screenの内容を1回表示する（1本ずつ順に点灯し、約8ミリ秒で一巡する）
void refresh() {
    for (int col = 0; col < SIZE; col++) {
        for (int row = 0; row < SIZE; row++) {
            digitalWrite(COL_PINS[row], screen[row][col] ? COL_ON : COL_OFF);
        }
        digitalWrite(ROW_PINS[7 - col], ROW_ON);
        delayMicroseconds(1000);
        digitalWrite(ROW_PINS[7 - col], ROW_OFF);
    }
    updateButtons();
}

// 表示を続けながら待つ（micro:bitのsleep()に相当）
void showFor(unsigned long duration) {
    unsigned long start = millis();
    while (millis() - start < duration) {
        refresh();
    }
}

// 着地したブロックと、落下中のブロックをscreenに書き込む
void drawGame() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            screen[row][col] = board[row][col];
        }
    }
    screen[y][x] = true;
}

bool isLineFull(int row) {
    for (int col = 0; col < SIZE; col++) {
        if (!board[row][col]) {
            return false;
        }
    }
    return true;
}

void setLine(int row, bool on) {
    for (int col = 0; col < SIZE; col++) {
        screen[row][col] = on;
    }
}

// そろった行を点滅させてから取り除き、上の行を1段ずつ下げる
void clearLine(int line) {
    setLine(line, false);
    showFor(200);
    setLine(line, true);
    showFor(200);

    for (int row = line; row > 0; row--) {
        for (int col = 0; col < SIZE; col++) {
            board[row][col] = board[row - 1][col];
        }
    }
    for (int col = 0; col < SIZE; col++) {
        board[0][col] = false;
    }
}

// ×印を表示し続ける（リセットボタンで最初から）
void gameOver() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            screen[row][col] = (row == col) || (row + col == SIZE - 1);
        }
    }
    while (true) {
        refresh();
    }
}

// 1マス落下させる。落下できなければ着地させる
void fall() {
    if (y < SIZE - 1 && !board[y + 1][x]) {
        y++;
        return;
    }

    board[y][x] = true;
    if (isLineFull(y)) {
        clearLine(y);
    }

    // 次のブロックを一番上に出す
    x = START_X;
    y = 0;
    if (board[y][x]) {
        gameOver();
    }
}

void setup() {
    for (int i = 0; i < SIZE; i++) {
        pinMode(ROW_PINS[i], OUTPUT);
        digitalWrite(ROW_PINS[i], ROW_OFF);
        pinMode(COL_PINS[i], OUTPUT);
        digitalWrite(COL_PINS[i], COL_OFF);
    }
    for (int i = 0; i < 2; i++) {
        pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    }
    lastFall = millis();
}

void loop() {
    if (wasPressed(LEFT) && x > 0 && !board[y][x - 1]) {
        x--;
    } else if (wasPressed(RIGHT) && x < SIZE - 1 && !board[y][x + 1]) {
        x++;
    }

    if (millis() - lastFall >= FALL_INTERVAL) {
        fall();
        lastFall = millis();
    }

    drawGame();
    refresh();
}