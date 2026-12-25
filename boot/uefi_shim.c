#include "uefi_shim.h"
#include "weos_assets.h"

#if defined(__x86_64__) || defined(_M_X64)
#define EFIAPI __attribute__((ms_abi))
#else
#define EFIAPI
#endif

typedef uint64_t UINTN;
typedef uint64_t EFI_STATUS;
typedef void* EFI_HANDLE;
typedef struct { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; } EFI_GUID;

typedef struct { uint64_t Signature; uint32_t Revision; uint32_t HeaderSize; uint32_t CRC32; uint32_t Reserved; } EFI_TABLE_HEADER;

typedef struct {
    uint16_t ScanCode;
    uint16_t UnicodeChar;
} EFI_INPUT_KEY;

typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    EFI_STATUS (EFIAPI *Reset)(struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This, uint8_t ExtendedVerification);
    EFI_STATUS (EFIAPI *ReadKeyStroke)(struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This, EFI_INPUT_KEY *Key);
    void* WaitForKey;
} EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

typedef struct {
    uint16_t Year;
    uint8_t Month;
    uint8_t Day;
    uint8_t Hour;
    uint8_t Minute;
    uint8_t Second;
    uint8_t Pad1;
    uint32_t Nanosecond;
    int16_t TimeZone;
    uint8_t Daylight;
    uint8_t Pad2;
} EFI_TIME;

typedef struct {
    EFI_TABLE_HEADER Hdr;
    EFI_STATUS (EFIAPI *GetTime)(EFI_TIME *Time, void *Capabilities);
    void* SetTime;
    void* GetWakeupTime;
    void* SetWakeupTime;
    void* SetVirtualAddressMap;
    void* ConvertPointer;
    void* GetVariable;
    void* GetNextVariableName;
    void* SetVariable;
    void* GetNextHighMonotonicCount;
    void (EFIAPI *ResetSystem)(int ResetType, EFI_STATUS ResetStatus, UINTN DataSize, void *ResetData);
} EFI_RUNTIME_SERVICES;

typedef struct {
    EFI_TABLE_HEADER Hdr;
    void* RaiseTPL; void* RestoreTPL;
    void* AllocatePages; void* FreePages; void* GetMemoryMap;
    EFI_STATUS (EFIAPI *AllocatePool)(int PoolType, UINTN Size, void **Buffer);
    EFI_STATUS (EFIAPI *FreePool)(void *Buffer);
    void* CreateEvent; void* SetTimer; void* WaitForEvent; void* SignalEvent; void* CloseEvent; void* CheckEvent;
    void* InstallProtocolInterface; void* ReinstallProtocolInterface; void* UninstallProtocolInterface;
    void* HandleProtocol; void* Reserved; void* RegisterProtocolNotify; void* LocateHandle; void* LocateDevicePath;
    void* InstallConfigurationTable; void* LoadImage; void* StartImage; void* Exit; void* UnloadImage;
    void* ExitBootServices; void* GetNextMonotonicCount;
    EFI_STATUS (EFIAPI *Stall)(UINTN Microseconds);
    void* SetWatchdogTimer; void* ConnectController; void* DisconnectController;
    void* OpenProtocol; void* CloseProtocol; void* OpenProtocolInformation;
    void* ProtocolsPerHandle; void* LocateHandleBuffer;
    EFI_STATUS (EFIAPI *LocateProtocol)(const EFI_GUID *Protocol, void *Registration, void **Interface);
} EFI_BOOT_SERVICES;

typedef struct {
    EFI_TABLE_HEADER Hdr;
    uint16_t* FirmwareVendor;
    uint32_t FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL* ConIn;
    EFI_HANDLE ConsoleOutHandle;
    void* ConOut;
    EFI_HANDLE StandardErrorHandle;
    void* StdErr;
    EFI_RUNTIME_SERVICES* RuntimeServices;
    EFI_BOOT_SERVICES* BootServices;
} EFI_SYSTEM_TABLE;

typedef struct {
    uint32_t Version;
    uint32_t HorizontalResolution;
    uint32_t VerticalResolution;
    int PixelFormat;
    uint32_t PixelInfo[4];
    uint32_t PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef struct {
    uint32_t MaxMode;
    uint32_t Mode;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION* Info;
    UINTN SizeOfInfo;
    uint64_t FrameBufferBase;
    UINTN FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL {
    EFI_STATUS (EFIAPI *QueryMode)(struct EFI_GRAPHICS_OUTPUT_PROTOCOL *This, uint32_t ModeNumber, UINTN *SizeOfInfo, EFI_GRAPHICS_OUTPUT_MODE_INFORMATION **Info);
    EFI_STATUS (EFIAPI *SetMode)(struct EFI_GRAPHICS_OUTPUT_PROTOCOL *This, uint32_t ModeNumber);
    void* Blt;
    EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE* Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;

typedef struct {
    int32_t RelativeMovementX;
    int32_t RelativeMovementY;
    int32_t RelativeMovementZ;
    uint8_t LeftButton;
    uint8_t RightButton;
} EFI_SIMPLE_POINTER_STATE;

typedef struct EFI_SIMPLE_POINTER_PROTOCOL {
    EFI_STATUS (EFIAPI *Reset)(struct EFI_SIMPLE_POINTER_PROTOCOL *This, uint8_t ExtendedVerification);
    EFI_STATUS (EFIAPI *GetState)(struct EFI_SIMPLE_POINTER_PROTOCOL *This, EFI_SIMPLE_POINTER_STATE *State);
    void* WaitForInput;
    void* Mode;
} EFI_SIMPLE_POINTER_PROTOCOL;

typedef struct {
    uint64_t CurrentX;
    uint64_t CurrentY;
    uint64_t CurrentZ;
    uint32_t ActiveButtons;
} EFI_ABSOLUTE_POINTER_STATE;

typedef struct {
    uint64_t AbsoluteMinX, AbsoluteMinY, AbsoluteMinZ;
    uint64_t AbsoluteMaxX, AbsoluteMaxY, AbsoluteMaxZ;
    uint32_t Attributes;
} EFI_ABSOLUTE_POINTER_MODE;

typedef struct EFI_ABSOLUTE_POINTER_PROTOCOL {
    EFI_STATUS (EFIAPI *Reset)(struct EFI_ABSOLUTE_POINTER_PROTOCOL *This, uint8_t ExtendedVerification);
    EFI_STATUS (EFIAPI *GetState)(struct EFI_ABSOLUTE_POINTER_PROTOCOL *This, EFI_ABSOLUTE_POINTER_STATE *State);
    void* WaitForInput;
    EFI_ABSOLUTE_POINTER_MODE* Mode;
} EFI_ABSOLUTE_POINTER_PROTOCOL;

static const EFI_GUID GOP_GUID = { 0x9042a9de, 0x23dc, 0x4a38, { 0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a } };
static const EFI_GUID ABS_PTR_GUID = { 0x8d59d32b, 0xc655, 0x4ae9, { 0x9b, 0x15, 0xf2, 0x59, 0x04, 0x99, 0x2a, 0x43 } };
static const EFI_GUID SIMPLE_PTR_GUID = { 0x31878c87, 0x0b75, 0x11d5, { 0x9a, 0x4f, 0x00, 0x90, 0x27, 0x3f, 0xc1, 0x4d } };

static EFI_SYSTEM_TABLE* g_st = 0;
static EFI_GRAPHICS_OUTPUT_PROTOCOL* g_gop = 0;
static EFI_ABSOLUTE_POINTER_PROTOCOL* g_abs_ptr = 0;
static EFI_SIMPLE_POINTER_PROTOCOL* g_rel_ptr = 0;

static uint32_t g_fb_w = 1024;
static uint32_t g_fb_h = 768;
static uint32_t g_fb_stride = 1024;
static uint32_t* g_hw_fb = 0;
static uint32_t* g_backbuf = 0;

static int32_t g_mx = 512;
static int32_t g_my = 384;
static bool g_ml_down = false;
static bool g_ml_prev = false;

extern void weos_main(void);

// Compact 8x8 bitmap font (ASCII 32..126)
static const uint8_t FONT8X8[95][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // ' '
    {0x18,0x3C,0x3C,0x18,0x18,0x00,0x18,0x00}, // '!'
    {0x36,0x36,0x00,0x00,0x00,0x00,0x00,0x00}, // '"'
    {0x36,0x36,0x7F,0x36,0x7F,0x36,0x36,0x00}, // '#'
    {0x0C,0x3E,0x03,0x1E,0x30,0x1F,0x0C,0x00}, // '$'
    {0x00,0x63,0x33,0x18,0x0C,0x66,0x63,0x00}, // '%'
    {0x1C,0x36,0x1C,0x6E,0x3B,0x33,0x6E,0x00}, // '&'
    {0x06,0x06,0x03,0x00,0x00,0x00,0x00,0x00}, // '''
    {0x18,0x0C,0x06,0x06,0x06,0x0C,0x18,0x00}, // '('
    {0x06,0x0C,0x18,0x18,0x18,0x0C,0x06,0x00}, // ')'
    {0x00,0x66,0x3C,0xFF,0x3C,0x66,0x00,0x00}, // '*'
    {0x00,0x0C,0x0C,0x3F,0x0C,0x0C,0x00,0x00}, // '+'
    {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C,0x06}, // ','
    {0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00}, // '-'
    {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C,0x00}, // '.'
    {0x60,0x30,0x18,0x0C,0x06,0x03,0x01,0x00}, // '/'
    {0x3E,0x63,0x73,0x7B,0x6F,0x67,0x3E,0x00}, // '0'
    {0x0C,0x0E,0x0C,0x0C,0x0C,0x0C,0x3F,0x00}, // '1'
    {0x1E,0x33,0x30,0x1C,0x06,0x33,0x3F,0x00}, // '2'
    {0x1E,0x33,0x30,0x1C,0x30,0x33,0x1E,0x00}, // '3'
    {0x38,0x3C,0x36,0x33,0x7F,0x30,0x78,0x00}, // '4'
    {0x3F,0x03,0x1F,0x30,0x30,0x33,0x1E,0x00}, // '5'
    {0x1C,0x06,0x03,0x1F,0x33,0x33,0x1E,0x00}, // '6'
    {0x3F,0x33,0x30,0x18,0x0C,0x0C,0x0C,0x00}, // '7'
    {0x1E,0x33,0x33,0x1E,0x33,0x33,0x1E,0x00}, // '8'
    {0x1E,0x33,0x33,0x3E,0x30,0x18,0x0E,0x00}, // '9'
    {0x00,0x0C,0x0C,0x00,0x00,0x0C,0x0C,0x00}, // ':'
    {0x00,0x0C,0x0C,0x00,0x00,0x0C,0x0C,0x06}, // ';'
    {0x18,0x0C,0x06,0x03,0x06,0x0C,0x18,0x00}, // '<'
    {0x00,0x00,0x3F,0x00,0x00,0x3F,0x00,0x00}, // '='
    {0x06,0x0C,0x18,0x30,0x18,0x0C,0x06,0x00}, // '>'
    {0x1E,0x33,0x30,0x18,0x0C,0x00,0x0C,0x00}, // '?'
    {0x3E,0x63,0x7B,0x7B,0x7B,0x03,0x1E,0x00}, // '@'
    {0x0C,0x1E,0x33,0x33,0x3F,0x33,0x33,0x00}, // 'A'
    {0x3F,0x66,0x66,0x3E,0x66,0x66,0x3F,0x00}, // 'B'
    {0x3C,0x66,0x03,0x03,0x03,0x66,0x3C,0x00}, // 'C'
    {0x1F,0x36,0x66,0x66,0x66,0x36,0x1F,0x00}, // 'D'
    {0x7F,0x46,0x16,0x1E,0x16,0x46,0x7F,0x00}, // 'E'
    {0x7F,0x46,0x16,0x1E,0x16,0x06,0x0F,0x00}, // 'F'
    {0x3C,0x66,0x03,0x03,0x73,0x66,0x7C,0x00}, // 'G'
    {0x33,0x33,0x33,0x3F,0x33,0x33,0x33,0x00}, // 'H'
    {0x1E,0x0C,0x0C,0x0C,0x0C,0x0C,0x1E,0x00}, // 'I'
    {0x78,0x30,0x30,0x30,0x33,0x33,0x1E,0x00}, // 'J'
    {0x67,0x66,0x36,0x1E,0x36,0x66,0x67,0x00}, // 'K'
    {0x0F,0x06,0x06,0x06,0x46,0x66,0x7F,0x00}, // 'L'
    {0x63,0x77,0x7F,0x7F,0x6B,0x63,0x63,0x00}, // 'M'
    {0x63,0x67,0x6F,0x7B,0x73,0x63,0x63,0x00}, // 'N'
    {0x1C,0x36,0x63,0x63,0x63,0x36,0x1C,0x00}, // 'O'
    {0x3F,0x66,0x66,0x3E,0x06,0x06,0x0F,0x00}, // 'P'
    {0x1E,0x33,0x33,0x33,0x3B,0x1E,0x38,0x00}, // 'Q'
    {0x3F,0x66,0x66,0x3E,0x36,0x66,0x67,0x00}, // 'R'
    {0x1E,0x33,0x07,0x0E,0x38,0x33,0x1E,0x00}, // 'S'
    {0x3F,0x2D,0x0C,0x0C,0x0C,0x0C,0x1E,0x00}, // 'T'
    {0x33,0x33,0x33,0x33,0x33,0x33,0x3F,0x00}, // 'U'
    {0x33,0x33,0x33,0x33,0x33,0x1E,0x0C,0x00}, // 'V'
    {0x63,0x63,0x63,0x6B,0x7F,0x77,0x63,0x00}, // 'W'
    {0x63,0x63,0x36,0x1C,0x1C,0x36,0x63,0x00}, // 'X'
    {0x33,0x33,0x33,0x1E,0x0C,0x0C,0x1E,0x00}, // 'Y'
    {0x7F,0x63,0x31,0x18,0x4C,0x66,0x7F,0x00}, // 'Z'
    {0x1E,0x06,0x06,0x06,0x06,0x06,0x1E,0x00}, // '['
    {0x03,0x06,0x0C,0x18,0x30,0x60,0x40,0x00}, // '\'
    {0x1E,0x18,0x18,0x18,0x18,0x18,0x1E,0x00}, // ']'
    {0x08,0x1C,0x36,0x63,0x00,0x00,0x00,0x00}, // '^'
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF}, // '_'
    {0x0C,0x0C,0x18,0x00,0x00,0x00,0x00,0x00}, // '`'
    {0x00,0x00,0x1E,0x30,0x3E,0x33,0x6E,0x00}, // 'a'
    {0x07,0x06,0x06,0x3E,0x66,0x66,0x3B,0x00}, // 'b'
    {0x00,0x00,0x1E,0x33,0x03,0x33,0x1E,0x00}, // 'c'
    {0x38,0x30,0x30,0x3E,0x33,0x33,0x6E,0x00}, // 'd'
    {0x00,0x00,0x1E,0x33,0x3F,0x03,0x1E,0x00}, // 'e'
    {0x1C,0x36,0x06,0x0F,0x06,0x06,0x0F,0x00}, // 'f'
    {0x00,0x00,0x6E,0x33,0x33,0x3E,0x30,0x1F}, // 'g'
    {0x07,0x06,0x36,0x6E,0x66,0x66,0x67,0x00}, // 'h'
    {0x0C,0x00,0x0E,0x0C,0x0C,0x0C,0x1E,0x00}, // 'i'
    {0x30,0x00,0x30,0x30,0x30,0x33,0x33,0x1E}, // 'j'
    {0x07,0x06,0x66,0x36,0x1E,0x36,0x67,0x00}, // 'k'
    {0x0E,0x0C,0x0C,0x0C,0x0C,0x0C,0x1E,0x00}, // 'l'
    {0x00,0x00,0x33,0x7F,0x7F,0x6B,0x63,0x00}, // 'm'
    {0x00,0x00,0x1F,0x33,0x33,0x33,0x33,0x00}, // 'n'
    {0x00,0x00,0x1E,0x33,0x33,0x33,0x1E,0x00}, // 'o'
    {0x00,0x00,0x3B,0x66,0x66,0x3E,0x06,0x0F}, // 'p'
    {0x00,0x00,0x6E,0x33,0x33,0x3E,0x30,0x78}, // 'q'
    {0x00,0x00,0x3B,0x6E,0x66,0x06,0x0F,0x00}, // 'r'
    {0x00,0x00,0x3E,0x03,0x1E,0x30,0x1F,0x00}, // 's'
    {0x08,0x0C,0x3E,0x0C,0x0C,0x2C,0x18,0x00}, // 't'
    {0x00,0x00,0x33,0x33,0x33,0x33,0x6E,0x00}, // 'u'
    {0x00,0x00,0x33,0x33,0x33,0x1E,0x0C,0x00}, // 'v'
    {0x00,0x00,0x63,0x6B,0x7F,0x7F,0x36,0x00}, // 'w'
    {0x00,0x00,0x63,0x36,0x1C,0x36,0x63,0x00}, // 'x'
    {0x00,0x00,0x33,0x33,0x33,0x3E,0x30,0x1F}, // 'y'
    {0x00,0x00,0x3F,0x19,0x0C,0x26,0x3F,0x00}, // 'z'
    {0x38,0x0C,0x0C,0x07,0x0C,0x0C,0x38,0x00}, // '{'
    {0x18,0x18,0x18,0x00,0x18,0x18,0x18,0x00}, // '|'
    {0x07,0x0C,0x0C,0x38,0x0C,0x0C,0x07,0x00}, // '}'
    {0x6E,0x3B,0x00,0x00,0x00,0x00,0x00,0x00}, // '~'
};

uint8_t weos_font_row(int32_t code, int32_t row) {
    if (row < 0 || row > 7) return 0;
    if (code >= 32 && code <= 126) return FONT8X8[code - 32][row];
    return 0;
}

static inline uint32_t blend_rgb(uint32_t dst, uint32_t sr, uint32_t sg, uint32_t sb, uint32_t a) {
    uint32_t inv = 255u - a;
    uint32_t dr = (dst >> 16) & 0xFFu;
    uint32_t dg = (dst >> 8) & 0xFFu;
    uint32_t db = dst & 0xFFu;
    uint32_t r = (sr * a + dr * inv) / 255u;
    uint32_t g = (sg * a + dg * inv) / 255u;
    uint32_t b = (sb * a + db * inv) / 255u;
    return (r << 16) | (g << 8) | b;
}

void weos_draw_text_aa(const char* s, int32_t x, int32_t y, uint32_t color) {
    if (!g_backbuf || !s) return;
    uint32_t sr = (color >> 16) & 0xFFu;
    uint32_t sg = (color >> 8) & 0xFFu;
    uint32_t sb = color & 0xFFu;
    int32_t cx = x;
    for (int i = 0; s[i] != '\0'; i++) {
        int code = (unsigned char)s[i];
        if (code < 32 || code > 126) { cx += 6; continue; }
        int gi = code - 32;
        const uint8_t* alpha = &WEOS_FONT_ALPHA[gi * WEOS_FONT_W * WEOS_FONT_H];
        for (int gy = 0; gy < WEOS_FONT_H; gy++) {
            int py = y + gy;
            if (py < 0 || py >= (int32_t)g_fb_h) continue;
            uint32_t* row = g_backbuf + (size_t)py * g_fb_w;
            for (int gx = 0; gx < WEOS_FONT_W; gx++) {
                uint8_t a = alpha[gy * WEOS_FONT_W + gx];
                if (a == 0) continue;
                int px = cx + gx;
                if (px < 0 || px >= (int32_t)g_fb_w) continue;
                row[px] = blend_rgb(row[px], sr, sg, sb, a);
            }
        }
        cx += WEOS_FONT_ADV[gi];
    }
}

void weos_draw_icon(int32_t id, int32_t x, int32_t y) {
    if (!g_backbuf || id < 0 || id >= WEOS_NUM_ICONS) return;
    const uint32_t* ic = WEOS_ICONS[id];
    for (int iy = 0; iy < WEOS_ICON_SZ; iy++) {
        int py = y + iy;
        if (py < 0 || py >= (int32_t)g_fb_h) continue;
        uint32_t* row = g_backbuf + (size_t)py * g_fb_w;
        for (int ix = 0; ix < WEOS_ICON_SZ; ix++) {
            uint32_t p = ic[iy * WEOS_ICON_SZ + ix];
            uint32_t a = (p >> 24) & 0xFFu;
            if (a == 0) continue;
            int px = x + ix;
            if (px < 0 || px >= (int32_t)g_fb_w) continue;
            uint32_t sr = (p >> 16) & 0xFFu;
            uint32_t sg = (p >> 8) & 0xFFu;
            uint32_t sb = p & 0xFFu;
            row[px] = (a == 255u) ? (p & 0xFFFFFFu) : blend_rgb(row[px], sr, sg, sb, a);
        }
    }
}

static inline int32_t clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

void weos_draw_wallpaper(int32_t idx) {
    if (!g_backbuf) return;
    // CutefishOS-inspired smooth multi-point mesh gradient wallpaper
    int32_t w = (int32_t)g_fb_w;
    int32_t h = (int32_t)g_fb_h;

    int32_t c0[3], c1[3], c2[3], c3[3];
    if (idx == 1) { // Nordic Aurora
        c0[0]=14; c0[1]=32; c0[2]=68;  c1[0]=16; c1[1]=185; c1[2]=129;
        c2[0]=6;  c2[1]=78; c2[2]=118; c3[0]=139; c3[1]=92; c3[2]=246;
    } else if (idx == 2) { // Sunset Coral
        c0[0]=49; c0[1]=46; c0[2]=129; c1[0]=244; c1[1]=114; c1[2]=182;
        c2[0]=251; c2[1]=146; c2[2]=60; c3[0]=124; c3[1]=58; c3[2]=237;
    } else if (idx == 3) { // Midnight Deep
        c0[0]=10; c0[1]=18; c0[2]=48;  c1[0]=37; c1[1]=99; c1[2]=235;
        c2[0]=15; c2[1]=23; c2[2]=62;  c3[0]=56; c3[1]=189; c3[2]=248;
    } else { // Cutefish Lagoon (default)
        c0[0]=24; c0[1]=72; c0[2]=168; c1[0]=56; c1[1]=189; c1[2]=248;
        c2[0]=18; c2[1]=112; c2[2]=176; c3[0]=129; c3[1]=140; c3[2]=248;
    }

    for (int32_t y = 0; y < h; y++) {
        int32_t ty = (y * 256) / h;
        int32_t it_y = 256 - ty;
        // Soft silky diagonal wave modulation
        int32_t wave = ((y * 3 + (y * y) / 480) & 255);
        if (wave > 128) wave = 256 - wave;
        uint32_t* row = g_backbuf + (size_t)y * w;
        for (int32_t x = 0; x < w; x++) {
            int32_t tx = (x * 256) / w;
            int32_t it_x = 256 - tx;
            int32_t w0 = (it_x * it_y) >> 8;
            int32_t w1 = (tx * it_y) >> 8;
            int32_t w2 = (it_x * ty) >> 8;
            int32_t w3 = (tx * ty) >> 8;
            int32_t r = (c0[0]*w0 + c1[0]*w1 + c2[0]*w2 + c3[0]*w3) >> 8;
            int32_t g = (c0[1]*w0 + c1[1]*w1 + c2[1]*w2 + c3[1]*w3) >> 8;
            int32_t b = (c0[2]*w0 + c1[2]*w1 + c2[2]*w2 + c3[2]*w3) >> 8;
            // Subtle silky highlight ribbon
            int32_t dx = x - (w / 2);
            int32_t dy = y - (h / 2) + (dx / 5);
            int32_t band = (dy > -120 && dy < 120) ? (120 - (dy < 0 ? -dy : dy)) : 0;
            int32_t boost = (band * 22) / 120;
            r = clamp_i(r + boost, 0, 255);
            g = clamp_i(g + boost + (wave >> 4), 0, 255);
            b = clamp_i(b + boost * 2, 0, 255);
            row[x] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
        }
    }
}

void weos_blur_rect(int32_t x, int32_t y, int32_t w, int32_t h) {
    // Fast horizontal + vertical 2-pass blur for genuine frosted-glass windows & dock
    if (!g_backbuf) return;
    int32_t x0 = clamp_i(x, 1, (int32_t)g_fb_w - 2);
    int32_t y0 = clamp_i(y, 1, (int32_t)g_fb_h - 2);
    int32_t x1 = clamp_i(x + w, 1, (int32_t)g_fb_w - 2);
    int32_t y1 = clamp_i(y + h, 1, (int32_t)g_fb_h - 2);
    for (int32_t py = y0; py < y1; py++) {
        uint32_t* row = g_backbuf + (size_t)py * g_fb_w;
        for (int32_t px = x0; px < x1; px++) {
            uint32_t p0 = row[px - 1], p1 = row[px], p2 = row[px + 1];
            uint32_t r = (((p0>>16)&0xFF)+((p1>>16)&0xFF)*2+((p2>>16)&0xFF)) >> 2;
            uint32_t g = (((p0>>8)&0xFF)+((p1>>8)&0xFF)*2+((p2>>8)&0xFF)) >> 2;
            uint32_t b = ((p0&0xFF)+(p1&0xFF)*2+(p2&0xFF)) >> 2;
            row[px] = (r << 16) | (g << 8) | b;
        }
    }
}

uint32_t weos_fb_width(void) { return g_fb_w; }
uint32_t weos_fb_height(void) { return g_fb_h; }
uint32_t weos_fb_stride(void) { return g_fb_w; }
uint32_t* weos_fb_backbuffer(void) { return g_backbuf; }

void weos_fb_present(void) {
    if (!g_hw_fb || !g_backbuf || g_backbuf == g_hw_fb) return;
    for (uint32_t y = 0; y < g_fb_h; y++) {
        uint32_t* dst = g_hw_fb + (size_t)y * g_fb_stride;
        uint32_t* src = g_backbuf + (size_t)y * g_fb_w;
        for (uint32_t x = 0; x < g_fb_w; x++) {
            dst[x] = src[x];
        }
    }
}

void weos_sleep_ms(uint32_t ms) {
    if (g_st && g_st->BootServices && g_st->BootServices->Stall) {
        g_st->BootServices->Stall((UINTN)ms * 1000ULL);
    }
}

uint32_t weos_rtc_hour(void) {
    EFI_TIME t;
    if (g_st && g_st->RuntimeServices && g_st->RuntimeServices->GetTime(&t, 0) == 0) return t.Hour;
    return 12;
}

uint32_t weos_rtc_minute(void) {
    EFI_TIME t;
    if (g_st && g_st->RuntimeServices && g_st->RuntimeServices->GetTime(&t, 0) == 0) return t.Minute;
    return 0;
}

uint32_t weos_rtc_second(void) {
    EFI_TIME t;
    if (g_st && g_st->RuntimeServices && g_st->RuntimeServices->GetTime(&t, 0) == 0) return t.Second;
    return 0;
}

int32_t weos_poll_key(void) {
    if (!g_st || !g_st->ConIn) return 0;
    EFI_INPUT_KEY k;
    if (g_st->ConIn->ReadKeyStroke(g_st->ConIn, &k) == 0) {
        if (k.UnicodeChar != 0) return (int32_t)k.UnicodeChar;
        return 0x10000 | (int32_t)k.ScanCode;
    }
    return 0;
}

static void poll_pointer(void) {
    g_ml_prev = g_ml_down;
    if (g_abs_ptr && g_abs_ptr->Mode) {
        EFI_ABSOLUTE_POINTER_STATE st;
        if (g_abs_ptr->GetState(g_abs_ptr, &st) == 0) {
            uint64_t mx = g_abs_ptr->Mode->AbsoluteMaxX;
            uint64_t my = g_abs_ptr->Mode->AbsoluteMaxY;
            if (mx > 0 && my > 0) {
                g_mx = (int32_t)((st.CurrentX * g_fb_w) / mx);
                g_my = (int32_t)((st.CurrentY * g_fb_h) / my);
            }
            g_ml_down = (st.ActiveButtons & 1) != 0;
        }
    } else if (g_rel_ptr) {
        EFI_SIMPLE_POINTER_STATE st;
        if (g_rel_ptr->GetState(g_rel_ptr, &st) == 0) {
            g_mx += st.RelativeMovementX / 16384;
            g_my += st.RelativeMovementY / 16384;
            if (g_mx < 0) g_mx = 0;
            if (g_my < 0) g_my = 0;
            if (g_mx >= (int32_t)g_fb_w) g_mx = (int32_t)g_fb_w - 1;
            if (g_my >= (int32_t)g_fb_h) g_my = (int32_t)g_fb_h - 1;
            g_ml_down = st.LeftButton != 0;
        }
    }
}

int32_t weos_mouse_x(void) { poll_pointer(); return g_mx; }
int32_t weos_mouse_y(void) { return g_my; }
bool weos_mouse_left_down(void) { return g_ml_down; }
bool weos_mouse_left_clicked(void) { return g_ml_down && !g_ml_prev; }

void weos_reboot(void) {
    if (g_st && g_st->RuntimeServices) g_st->RuntimeServices->ResetSystem(0, 0, 0, 0); // EfiResetCold
    while (1) {}
}

void weos_shutdown(void) {
    if (g_st && g_st->RuntimeServices) g_st->RuntimeServices->ResetSystem(2, 0, 0, 0); // EfiResetShutdown
    while (1) {}
}

int32_t weos_arch_id(void) {
#if defined(__aarch64__) || defined(_M_ARM64)
    return 1;
#else
    return 0;
#endif
}

// Required symbol for MSVC/LLD when using large stack or freestanding PE
int _fltused = 0;

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE* SystemTable) {
    (void)ImageHandle;
    g_st = SystemTable;

    if (g_st->BootServices->LocateProtocol(&GOP_GUID, 0, (void**)&g_gop) != 0 || !g_gop) {
        return 1;
    }

    // Pick best mode <= 1280x800 (prefer 1280x800 or 1024x768)
    uint32_t best_mode = g_gop->Mode->Mode;
    uint32_t best_area = 0;
    for (uint32_t m = 0; m < g_gop->Mode->MaxMode; m++) {
        EFI_GRAPHICS_OUTPUT_MODE_INFORMATION* info = 0;
        UINTN sz = 0;
        if (g_gop->QueryMode(g_gop, m, &sz, &info) == 0 && info) {
            if (info->HorizontalResolution <= 1280 && info->VerticalResolution <= 800) {
                uint32_t area = info->HorizontalResolution * info->VerticalResolution;
                if (area > best_area) {
                    best_area = area;
                    best_mode = m;
                }
            }
        }
    }
    g_gop->SetMode(g_gop, best_mode);

    g_fb_w = g_gop->Mode->Info->HorizontalResolution;
    g_fb_h = g_gop->Mode->Info->VerticalResolution;
    g_fb_stride = g_gop->Mode->Info->PixelsPerScanLine;
    g_hw_fb = (uint32_t*)(uintptr_t)g_gop->Mode->FrameBufferBase;
    void* pool_buf = 0;
    if (g_st->BootServices->AllocatePool(2, (UINTN)g_fb_w * g_fb_h * 4, &pool_buf) == 0 && pool_buf) {
        g_backbuf = (uint32_t*)pool_buf;
    } else {
        g_backbuf = g_hw_fb;
    }
    g_mx = (int32_t)(g_fb_w / 2);
    g_my = (int32_t)(g_fb_h / 2);

    g_st->BootServices->LocateProtocol(&ABS_PTR_GUID, 0, (void**)&g_abs_ptr);
    g_st->BootServices->LocateProtocol(&SIMPLE_PTR_GUID, 0, (void**)&g_rel_ptr);

    weos_main();
    return 0;
}
