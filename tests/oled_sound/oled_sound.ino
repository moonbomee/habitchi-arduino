#include <U8g2lib.h>
#include "Sound.h"
#include "Sprites.h"
#include "SpritesWonsaki.h"
#include "SpritesSaero.h"
#include "SpritesDoguri.h"

const uint8_t OLED_ADDRESS = 0x3C;
const unsigned long STEP_MS = 4000;
const uint8_t SOUND_COUNT = 10;

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

struct TestSprite {
  const uint8_t* bitmap;
  uint8_t faceY;
  bool hasFace;
};

const TestSprite SPRITES[] = {
  {SPRITE_EGG, 0, false},
  {SPRITE_WONSAKI_BABY, WONSAKI_FACE_Y_BABY, true},
  {SPRITE_WONSAKI_CHILD, WONSAKI_FACE_Y_CHILD, true},
  {SPRITE_WONSAKI_HEALTHY, WONSAKI_FACE_Y_HEALTHY, true},
  {SPRITE_WONSAKI_WEAK, WONSAKI_FACE_Y_WEAK, true},
  {SPRITE_WONSAKI_OBESE, WONSAKI_FACE_Y_OBESE, true},
  {SPRITE_SAERO_BABY, SAERO_FACE_Y_BABY, true},
  {SPRITE_SAERO_CHILD, SAERO_FACE_Y_CHILD, true},
  {SPRITE_SAERO_HEALTHY, SAERO_FACE_Y_HEALTHY, true},
  {SPRITE_SAERO_WEAK, SAERO_FACE_Y_WEAK, true},
  {SPRITE_SAERO_OBESE, SAERO_FACE_Y_OBESE, true},
  {SPRITE_DOGURI_BABY, DOGURI_FACE_Y_BABY, true},
  {SPRITE_DOGURI_CHILD, DOGURI_FACE_Y_CHILD, true},
  {SPRITE_DOGURI_HEALTHY, DOGURI_FACE_Y_HEALTHY, true},
  {SPRITE_DOGURI_WEAK, DOGURI_FACE_Y_WEAK, true},
  {SPRITE_DOGURI_OBESE, DOGURI_FACE_Y_OBESE, true},
  {SPRITE_TOMB, 0, false}
};

const uint8_t SPRITE_COUNT = sizeof(SPRITES) / sizeof(SPRITES[0]);

const char* const SOUND_NAMES[SOUND_COUNT] = {
  "Click", "Alarm", "Warning", "Eat", "Happy", "Sneeze", "Pain", "Hatch", "Evolve", "Death"
};

uint8_t step = 0;
unsigned long stepStartMs = 0;

void drawStep() {
  const TestSprite& sprite = SPRITES[step % SPRITE_COUNT];
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x10_tr);
  oled.drawStr(0, 8, SOUND_NAMES[step % SOUND_COUNT]);
  oled.drawXBMP(48, 12, SPRITE_W, SPRITE_H, sprite.bitmap);
  if (sprite.hasFace) {
    oled.setDrawColor(2);
    oled.drawXBMP(48 + FACE_X, 12 + sprite.faceY, FACE_W, FACE_H, FACE_NORMAL);
    oled.setDrawColor(1);
  }
  oled.setFont(u8g2_font_unifont_t_korean1);
  oled.drawUTF8(28, 62, "소리 시험");
  oled.sendBuffer();
}

void playStep() {
  Sound::play((SoundId)(step % SOUND_COUNT));
}

void setup() {
  oled.setI2CAddress(OLED_ADDRESS * 2);
  oled.begin();
  oled.setBitmapMode(1);
  Sound::setup();
  drawStep();
  playStep();
  stepStartMs = millis();
}

void loop() {
  Sound::update();
  if (millis() - stepStartMs < STEP_MS) return;
  stepStartMs = millis();
  step = (step + 1) % (SPRITE_COUNT * SOUND_COUNT);
  drawStep();
  playStep();
}
