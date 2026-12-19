/* identical to func_80022474 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8001CBE8(s32, s16, void *, void *);
void func_80039498(s32, s32);
void func_800395D4(int, int, int, int);
void *func_8004763C(s32 *, s32, s32);
void func_8005BA00(s32, s32 *);

struct Packed8 {
    s32 a;
    s32 b;
} __attribute__((packed));
extern struct Packed8 D_80010908;
extern u8 D_8009DB00;

typedef struct {
    u8 _pad0[0x21];
    u8 f21;
    s16 f22;
    u8 _pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} ESP_WORK;
extern ESP_WORK *D_800DCB88;

void func_80022474(void) {
    s32 sp10[4];
    struct Packed8 sp20;
    void *temp_v0;

    sp20 = D_80010908;
    if (D_800DCB88->f21 >= 6) {
        sp10[0] = D_800DCB88->f34;
        sp10[1] = D_800DCB88->f36;
        sp10[2] = D_800DCB88->f38;
        temp_v0 = func_8004763C(sp10, 0x1F4, 5);
        if (temp_v0 != NULL) {
            func_8005BA00(0x031D0001, sp10);
            func_8001CBE8(0x030F2000, D_800DCB88->f22, &D_8009DB00, (s8 *)D_800DCB88 + 0x34);
            if (((u8 *)temp_v0)[8] < 0x10) {
                func_80039498(8, 0);
                func_800395D4(0xE, 0xB4, 0x3C, 0);
            }
        }
    }
}
