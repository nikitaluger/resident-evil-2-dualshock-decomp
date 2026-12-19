/* identical to func_80090A14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800914D4(void *arg0, void *arg1);
extern s32 D_80012628;
extern void (*D_800B26B8)(s32 *arg0, u8 *arg1);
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

u8 *func_800909CC(ArgStruct *arg0) {
    u8 *p;
    void *temp_s0;
    Block *src;
    Block *dst;

    p = &D_800B26BE[0];
    __repair_rows: {
        if (*p >= 2) {
            D_800B26B8(&D_80012628, (u8 *)arg0);
        }
    }
if (0) goto __repair_rows;
    temp_s0 = &arg0->m1C;
    func_800914D4(temp_s0, arg0);
    arg0->m1C |= 0xFFFFFF;
    D_800B26B4->m8(D_800B26B4->m18, temp_s0, 0x40, 0);
    p += 0xE;
    dst = (Block *)p;
    src = (Block *)arg0;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != (Block *)arg0 + 5);
    *(Tail *)dst = *(Tail *)src;
    return (u8 *)arg0;
}
