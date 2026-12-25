#ifndef WEOS_UEFI_SHIM_H
#define WEOS_UEFI_SHIM_H

#include <stdint.h>
#include <stdbool.h>

// Framebuffer info provided to Zpxv kernel
uint32_t weos_fb_width(void);
uint32_t weos_fb_height(void);
uint32_t weos_fb_stride(void);
uint32_t* weos_fb_backbuffer(void);
void weos_fb_present(void);

// Timing & RTC
void weos_sleep_ms(uint32_t ms);
uint32_t weos_rtc_hour(void);
uint32_t weos_rtc_minute(void);
uint32_t weos_rtc_second(void);

// Input polling (returns 0 if no key)
int32_t weos_poll_key(void);
int32_t weos_mouse_x(void);
int32_t weos_mouse_y(void);
bool weos_mouse_left_down(void);
bool weos_mouse_left_clicked(void);

// Power control
void weos_reboot(void);
void weos_shutdown(void);

// Architecture string helper (0 = x86_64, 1 = arm64)
int32_t weos_arch_id(void);

// Minimal 8x8 ASCII + Turkish glyph lookup (returns 1 byte row 0..7)
uint8_t weos_font_row(int32_t code, int32_t row);

// WeOS v0.2 Smooth Graphics Helpers (using embedded AA font & RGBA squircle icons)
void weos_draw_text_aa(const char* s, int32_t x, int32_t y, uint32_t color);
void weos_draw_icon(int32_t id, int32_t x, int32_t y);
void weos_draw_wallpaper(int32_t idx);
void weos_blur_rect(int32_t x, int32_t y, int32_t w, int32_t h);

#endif
