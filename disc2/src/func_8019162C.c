/* identical to func_8019162C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_8019162C;

typedef struct {
    u8 pad0[0x228C];
    Vec3_8019162C eye;
    Vec3_8019162C tgt;
} Eye_8019162C;

typedef struct {
    u8 pad0[0x1A4];
    void (*table[4])(void);
    u8 pad1B4[0x208 - 0x1B4];
    void *p208;
} Global_8019162C;

extern Eye_8019162C func_801915B8;
extern Global_8019162C D_801936BC;
extern s32 D_800DCB60[];
extern s32 D_800CFB2C;

void func_80076C68(Vec3_8019162C *arg0, Vec3_8019162C *arg1);
void func_8008DDDC(s32 arg0);
void func_80192A00(void);

void func_8019162C(void) {
    func_80076C68(&func_801915B8.eye, &func_801915B8.tgt);
    func_8008DDDC(0xD0);
    gte_SetRotMatrix(D_800DCB60);
    gte_SetTransMatrix(D_800DCB60);
    D_801936BC.table[*(u16 *)D_801936BC.p208]();
    if (D_800CFB2C & 0x100) {
        func_80192A00();
    }
}
