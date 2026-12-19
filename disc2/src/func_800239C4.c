/* identical to func_800239C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318(s32, u32);
s32 func_8001CBE8(s32, s16, s32, void *);
extern s32 D_800D480C;
extern u8 D_800D8CA8;
typedef struct { u16 f0; u8 pad[122]; } Slot_800D8D08;
extern Slot_800D8D08 D_800D8CC0[];
extern void *D_800DCB88;

typedef struct {
    s8 m0;
    s8 m1;
    char pad2[0x2];
    u16 m4;
    char pad6[0xC];
    u16 m12;
    u16 m14;
    char pad16[0x2];
    u16 m18;
    char pad1A[0x2];
    u8 m1C;
    char pad1D[0x5];
    s16 m22;
    char pad24[0x16];
    u16 m3A;
    char pad3C[0x30];
    s32 m6C;
} Rec;

typedef struct {
    char pad0[0x4];
    u16 m4;
    char pad6[0x12];
    u16 m18;
} Rec2;

void func_800239C4(void) {
    u16 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;
    void *temp_a0;
    Rec *p;
    u32 modres;

    if (func_80077318((s32) &D_800D480C, 0x76U) != 0) {
        p = (Rec *)D_800DCB88;
        temp_v0 = p->m14 + 1;
        p->m14 = temp_v0;
        if ((u32) (temp_v0 & 0xFFFF) >= 0x5B) {
            p->m1 = 0;
            p->m0 = 0;
            p->m18 = 0;
        } else if (!((p->m12 % 5) & 0xFFFF)) {
            p->m4 = (u16) ((p->m4 * 0x50) / 100);
            { u32 t1c = p->m1C << 0x18; u32 t3a = p->m3A | 0x10000; temp_v1 = func_8001CBE8(t1c | t3a, p->m22, p->m6C, (void *)((u8 *)p + 0x2C)) & 0xFF; }
            if (temp_v1 < 0xFFU) {
                modres = (u32) ((temp_v1 * 0x7C) + &D_800D8CA8);
                ((Rec2 *) modres)->m18 = 0xB803;
                ((Rec2 *) modres)->m4 = (u16) (((Rec *) D_800DCB88)->m4);
            }
        }
    } else {
        p = (Rec *)D_800DCB88;
        p->m18 = 0x8000;
        if (!(modres = p->m12 % 5)) {
            { u32 t1c = p->m1C << 0x18; u32 t3a = p->m3A | 0x10000; temp_v1_2 = func_8001CBE8(t1c | t3a, p->m22, p->m6C, (void *)((u8 *)p + 0x2C)) & 0xFF; }
            if (temp_v1_2 < 0xFFU) {
                D_800D8CC0[temp_v1_2].f0 = 0xB803;
            }
        }
    }
    ((Rec *) D_800DCB88)->m12 = (u16) (((Rec *) D_800DCB88)->m12 + 1);
}
