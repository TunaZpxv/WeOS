#ifndef WEOS_ASSETS_H
#define WEOS_ASSETS_H
#include <stdint.h>
#define WEOS_FONT_W 12
#define WEOS_FONT_H 20
#define WEOS_ICON_SZ 48
#define WEOS_NUM_ICONS 7
extern const uint8_t WEOS_FONT_ADV[95];
extern const uint8_t WEOS_FONT_ALPHA[95 * WEOS_FONT_W * WEOS_FONT_H];
extern const uint32_t WEOS_ICONS[WEOS_NUM_ICONS][WEOS_ICON_SZ * WEOS_ICON_SZ];
#endif
