/* identical to func_80090B18 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800914D4(void *arg0, void *arg1);
extern s32 D_80012640;
extern void (*D_800B26B8)(s32 *arg0, u8 *arg1, void *arg2);
extern u8 D_800B26BE[];

typedef struct {
    char pad0[8];
    void (*m8)(s32 arg0, void *arg1, s32 arg2, s32 arg3);
    char padC[0xC];
    s32 m18;
} D_800B26F8_struct;
extern D_800B26F8_struct *D_800B26B4;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
} Block;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Tail;

typedef struct {
    char pad0[0x1C];
    s32 m1C;
} ArgStruct;

void func_80090AD0(s32 arg0, ArgStruct *arg1) {
    u8 *p;
    void *temp_s0;
    Block *src;
    Block *dst;

    p = &D_800B26BE[0];
    if (*p >= 2) {
        D_800B26B8(&D_80012640, (u8 *)arg0, arg1);
    }
    temp_s0 = &arg1->m1C;
    func_800914D4(temp_s0, arg1);
    arg1->m1C = (arg1->m1C & 0xFF000000) | (arg0 & 0xFFFFFF);
    D_800B26B4->m8(D_800B26B4->m18, temp_s0, 0x40, 0);
    p += 0xE;
    dst = (Block *)p;
    src = (Block *)arg1;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != (Block *)arg1 + 5);
    *(Tail *)dst = *(Tail *)src;
}
