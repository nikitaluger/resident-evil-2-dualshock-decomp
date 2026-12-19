void espSpawn(s32, s16, void *, void *);
void padVibSet0(s32, s32);
void padVibFadeSet(int, int, int, int);
void *findHitEntity(s32 *, s32, s32);
void stageSoundEffect(s32, s32 *);

struct Packed8 {
    s32 a;
    s32 b;
} __attribute__((packed));
extern struct Packed8 D_80010908;
extern u8 GsIDMATRIX;

typedef struct {
    u8 _pad0[0x21];
    u8 f21;
    s16 f22;
    u8 _pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} ESP_WORK;
extern ESP_WORK *gEspCurrent;

void func_80022474(void) {
    s32 sp10[4];
    struct Packed8 sp20;
    void *temp_v0;

    sp20 = D_80010908;
    if (gEspCurrent->f21 >= 6) {
        sp10[0] = gEspCurrent->f34;
        sp10[1] = gEspCurrent->f36;
        sp10[2] = gEspCurrent->f38;
        temp_v0 = findHitEntity(sp10, 0x1F4, 5);
        if (temp_v0 != NULL) {
            stageSoundEffect(0x031D0001, sp10);
            espSpawn(0x030F2000, gEspCurrent->f22, &GsIDMATRIX, (s8 *)gEspCurrent + 0x34);
            if (((u8 *)temp_v0)[8] < 0x10) {
                padVibSet0(8, 0);
                padVibFadeSet(0xE, 0xB4, 0x3C, 0);
            }
        }
    }
}
