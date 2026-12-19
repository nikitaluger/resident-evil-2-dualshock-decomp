/* identical to func_80091E70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned long u_long; typedef unsigned short u_short; typedef unsigned char u_char;
typedef struct { short x, y, w, h; } RECT;
struct Debug91E { u_char version; u_char b1; u_char level; u_char reverse; short w; short h; };
extern u_char D_800B26BC;
#define info (*(struct Debug91E *)&D_800B26BC)
#define CLAMP(value, low, high) value < low ? low : (value > high ? high : value)
#define CMD_CLEAR_CACHE 0x01000000
#define CMD_COPY_CPU_TO_VRAM 0xA0000000
#define STATUS_READY_TO_RECEIVE_CMD (1 << 26)
extern volatile s32 *D_800B278C;
extern volatile s32 *D_800B2790;
extern volatile s32 **D_800B2794;
extern volatile s32 *D_800B2798;
extern volatile s32 *D_800B279C;
extern void func_80092C84(void);
extern s32 func_80092CB8(void);
#define GPU_DATA D_800B278C
#define GPU_STATUS D_800B2790
#define DMA2_MADR D_800B2794
#define DMA2_BCR D_800B2798
#define DMA2_CHCR D_800B279C
#define set_alarm func_80092C84
#define get_alarm func_80092CB8
int func_80091E28(RECT* rect, u_long* data) {
    int to_write;
    int size;
    int var_s0;
    int var_s4;

    var_s4 = 0;
    set_alarm();
    rect->w = CLAMP(rect->w, 0, info.w);
    rect->h = CLAMP(rect->h, 0, info.h);
    to_write = (rect->w * rect->h + 1) / 2;
    if (to_write <= 0) {
        return -1;
    }
    var_s0 = to_write % 16;
    size = to_write / 16;
    while (!(*GPU_STATUS & STATUS_READY_TO_RECEIVE_CMD)) {
        if (get_alarm()) {
            return -1;
        }
    }

    *GPU_STATUS = STATUS_READY_TO_RECEIVE_CMD;
    *GPU_DATA = CMD_CLEAR_CACHE;
    *GPU_DATA = var_s4 ? 0xB0000000 : CMD_COPY_CPU_TO_VRAM;
    *GPU_DATA = *(s32*)&rect->x;
    *GPU_DATA = *(s32*)&rect->w;

    while (var_s0--) {
        *GPU_DATA = *data++;
    }
    if (size) {
        *GPU_STATUS = 0x04000002;
        *DMA2_MADR = data;
        *DMA2_BCR = size << 16 | 0x10;
        *DMA2_CHCR = 0x01000201;
    }
    return 0;
}
