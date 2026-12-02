#!/bin/sh
cd "$(dirname "$0")" || exit 1
MAIN=../habitchi
for f in Pins.h Sound.h Sound.cpp Sprites.h SpritesWonsaki.h SpritesSaero.h SpritesDoguri.h; do
  cp "$MAIN/$f" oled_sound/
done
echo "oled_sound copies updated"
