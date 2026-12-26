# Tetris by Arduino 🎮

![ブレッドボード上に組み立てたテトリス。LED マトリクスにゲームオーバーの × 印が表示されている](./images/photo.jpg)

Tetris by Arduino は、Arduino Uno と 8×8 の LED マトリクス、スイッチ 2 個で遊べる小さなテトリスです。外部ライブラリは使っていません。

## How to play 🕹️

- 左右のスイッチでブロックを動かします。ブロックは 1 秒ごとに 1 マス落ちます。
- 横 1 列がそろうと、点滅して消えます。
- 新しいブロックを置けなくなるとゲームオーバーで、× 印が表示されます。Arduino のリセットボタンを押すと最初から遊べます。

8×8 の画面に合わせて、ブロックは 1〜4 マスの小さめの 10 種類です。回転はありません。

```text
■■■  ■□□  □■□  □□■  ■■□
□□□  ■■■  ■■■  ■■■  ■■□

■□□  ■■□  ■□□  ■□□  □■□
□□□  □□□  ■□□  ■■□  ■■□
```

## Wiring 🔌

### Parts

- Arduino Uno
- 8×8 LED マトリクス（単色）
- タクトスイッチ × 2
- 220Ω 抵抗 × 8
- ブレッドボード × 2、ジャンパー線

### Wiring diagram

![実体配線図](./images/wiring.png)

図の R1〜R8 が＋側、C1〜C8 が−側の端子です。LED マトリクスは 2 枚のブレッドボードにまたがるように挿します。

### LED matrix

横の位置を選ぶ端子が＋側（アノード）、縦の位置を選ぶ端子が−側（カソード）です。＋側の 8 本には、220Ω の抵抗を 1 本ずつ入れます。

| 横の位置（左から） | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 図の端子 | R8 | R7 | R6 | R5 | R4 | R3 | R2 | R1 |
| Arduino のピン | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 |

| 縦の位置（上から） | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 図の端子 | C1 | C2 | C3 | C4 | C5 | C6 | C7 | C8 |
| Arduino のピン | 10 | 11 | 12 | A0 | A1 | A2 | A3 | A4 |

LED マトリクスの端子の並び順や＋−の向きは製品によって異なるため、データシートを確認してください。

### Switches

| スイッチ | Arduino のピン | 反対側 |
| --- | --- | --- |
| 左 | A5 | GND |
| 右 | 13 | GND |

内部プルアップを使うため、スイッチ用の抵抗は不要です。

## Setup locally 🖥️

Arduino に書き込む場合は以下の手順に従ってください。

### Attention

- 事前に [Arduino CLI](https://arduino.github.io/arduino-cli/latest/installation/) をインストールしておく必要があります。
- `tetris-by-arduino.ino` は消さないでください。Arduino のビルドには、フォルダ名と同じ名前の `.ino` ファイルが必要です。同じ理由で、フォルダ名も変えないでください。

### 1. clone git repository

```bash
git clone "https://github.com/Juna1013/tetris-by-arduino" && cd "./tetris-by-arduino"
```

### 2. install board package

```bash
arduino-cli core install arduino:avr
```

### 3. check port

Arduino を USB で接続し、ポート名（例: `/dev/cu.usbmodem101`、`COM3`）を確認します。

```bash
arduino-cli board list
```

### 4. compile and upload

`<ポート名>` を手順 3 で確認したものに置き換えて実行します。

```bash
arduino-cli compile --upload -b arduino:avr:uno -p <ポート名> .
```

書き込みが終わると、すぐにゲームが始まります。

## Customize 🔧

ゲームのコードはすべて `main.ino` にあります。

- ブロックの種類: `BLOCKS` に 1 行足すと増やせます。
- 落ちる速さ: `FALL_INTERVAL`（ミリ秒）を小さくすると速くなります。
- ピン配置: `ROW_PINS`、`COL_PINS`、`BUTTON_PINS` で変えられます。
