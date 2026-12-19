/* identical to func_80014CD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 Sound_size;
    u16 Data_size;
    u32 Sector_offset;
    u8 Sound_sum;
    u8 Data_sum;
    u16 Free;
} DOOR_INFO;

typedef struct {
    u8 b[0xC38];
} SND_RAW;

typedef struct {
    u8 Edt[0xC30];
    u32 Vh_offset;
    u32 Pad;
} DOOR_SND_HEAD;

void func_8005CF48(void);
s16 func_80085320(s32 arg0, s16 arg1, s32 arg2);
s16 func_80085D88(s16 arg0);
u32 func_80012FB8(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void func_8002BDA8(u32 arg0, u32 arg1);
void func_800796E0(s32 arg0);
void func_80084E78(s16 arg0);
s16 func_80085A24(s32 arg0, s16 arg1);
s32 func_80031FB0();

extern s32 *D_800CE508[];
extern u16 D_8009A46C[];
extern u8 D_8009A4DC[];
extern u16 D_80098860[];
extern u8 D_80098862[];
extern u8 D_8001084C[];
extern s32 D_800C3A3C;
extern s32 D_800CFB2C;
extern s32 D_800CFB90[];
extern s8 D_800D4C00[];
extern u8 D_800D52B8[];
extern s32 D_800D7558;
extern s32 D_800DBB30;
extern s32 D_800A7F68;

void func_80014CD0(void) {
    s16 Bg_clr_sw;
    u32 Sound_size;
    u8 *pDoor_info;
    u8 Door_no;
    u32 File_no;
    u32 Wait_ctr;
    u8 Sound_sum;
    s16 Vab_ret;
    u32 Address;
    u8 *pCd;
    s8 *pVab;

    Bg_clr_sw = 0;
    pCd = D_800D52B8;
    Door_no = ((u8 *)D_800CE508[0])[0xC];
retry:
    func_800796E0(0);
    pDoor_info = D_8009A4DC + ((u8 *)D_800CE508[0])[0xC] * 12;
    D_800CFB90[0] |= 0x20000;
    while (D_800C3A3C != 0) {
        func_80031FB0(1);
    }
    File_no = D_8009A46C[Door_no];
    Sound_size = *(u16 *)pDoor_info;
    Sound_sum = pDoor_info[8];
    *(u32 *)(pCd + 0x14) = D_80098860[File_no * 4] + ((u32)D_80098862[File_no * 8] << 16);
    Address = 0x801A1000 - Sound_size;
    *(u32 *)(pCd + 8) = Sound_size;
    *(u8 *)(pCd + 0x1E) = Sound_sum;
    func_80012FB8(File_no, (u32 *)Address, 3, D_8001084C);
    *(SND_RAW *)0x801FB700 = *(SND_RAW *)Address;
    D_800DBB30 = 0x801FB700;
    D_800D7558 = ((DOOR_SND_HEAD *)0x801FB700)->Vh_offset + 0x801FB700;
    pVab = D_800D4C00;
    if (*pVab >= 0) {
        func_80084E78(*pVab);
        *pVab = -1;
    }
    Wait_ctr = 0;
    while ((Vab_ret = func_80085D88(0)) == 0) {
        func_80031FB0(1);
    }
    do {
        Vab_ret = func_80085320(D_800D7558, 0, 0x3DC50);
        D_800D4C00[0] = (s8)Vab_ret;
        if ((D_800CFB2C & 0x10000) == 0 && !Bg_clr_sw) {
            func_8002BDA8(2, 0);
            Bg_clr_sw = 1;
        }
        func_80031FB0(1);
        Wait_ctr++;
        if (Wait_ctr > 0xB4) {
            goto retry;
        }
    } while ((s8)D_800D4C00[0] == -1);
    Wait_ctr = 0;
    do {
        func_80031FB0(1);
        Wait_ctr++;
        if (Wait_ctr > 0xB4) {
            goto retry;
        }
        Vab_ret = func_80085A24(0x801A1C38 - Sound_size, (s16)D_800D4C00[0]);
    } while (Vab_ret == -1);
    D_800A7F68 = 0;
    do {
        func_8005CF48();
        if ((D_800CFB2C & 0x10000) == 0 && !Bg_clr_sw) {
            func_8002BDA8(2, 0);
            Bg_clr_sw = 1;
        }
        func_80031FB0(1);
        Vab_ret = func_80085D88(0);
    } while (Vab_ret == 0);
    D_800CFB90[0] &= ~0x20000;
}
