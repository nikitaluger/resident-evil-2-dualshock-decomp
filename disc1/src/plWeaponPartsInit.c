/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

u32 updateMotionSequence(u8 *, u32, u32, u32); /* matched callee */
s32 isEventFlagSet(s32, u32); /* matched callee */
s32 initKageWork9(u8 *, s32, s32, s32, void *); /* extern */
void plResetWeaponSinParts(u8 *);                        /* extern */
extern u8 D_800CE61A;
extern s32 gSysEventFlg;
extern s32 Common_flg;

/* One parts-work entry (PARTS_W, 0xAC bytes); only the fields this function uses. */
typedef struct {
    /* 0x00 */ s32 Be_flg;
    u8 pad04[0x28];
    /* 0x2C */ s32 Pos_x;
    /* 0x30 */ s32 Pos_y;
    /* 0x34 */ s32 Pos_z;
    u8 pad38[0x30];
    /* 0x68 */ s16 unk68;
    /* 0x6A */ s16 unk6A;
    /* 0x6C */ s16 unk6C;
    u8 pad6E[6];
    /* 0x74 */ void *pSuper;
    u8 pad78[0x1C];
    /* 0x94 */ void *pOya_parts;
    /* 0x98 */ union {
        u8 bytes[0x14];
        s16 h[10];
    } Free;
} PartsW;

/* Work struct shared by the player and enemies (ENEMY_WORK in the original
   source); only the fields this function touches. */
typedef struct {
    u8 pad00[4];
    /* 0x04 */ u32 Routine_0;
    /* 0x08 */ u8 Id;
    u8 pad09[0x87];
    /* 0x90 */ s16 unk90;
    /* 0x92 */ s16 unk92;
    u8 pad94[4];
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    u8 padA0[0x6E];
    /* 0x10E */ u16 Type;
    u8 pad110[0x3C];
    /* 0x14C */ u32 Move; /* Move_no / Move_cnt / Move_hokan packed in one word */
    u8 pad150[0x1C];
    /* 0x16C */ void *pKage_work;
    u8 pad170[0x10];
    /* 0x180 */ u32 unk180; /* motion frame data */
    /* 0x184 */ u32 unk184; /* motion sequence table */
    u8 pad188[0x10];
    /* 0x198 */ PartsW *pSin_parts_ptr;
    u8 pad19C[0x18];
    /* 0x1B4 */ void *unk1B4;
    /* 0x1B8 */ void *unk1B8;
    u8 pad1BC[4];
    /* 0x1C0 */ u8 unk1C0;
    /* 0x1C1 */ u8 unk1C1;
    u8 pad1C2[6];
    /* 0x1C8 */ s16 unk1C8;
    u8 pad1CA[2];
    /* 0x1CC */ s16 unk1CC;
    u8 pad1CE[2];
    /* 0x1D0 */ s16 unk1D0;
    u8 pad1D2[1];
    /* 0x1D3 */ u8 Damage_cnt;
} EmWork;

/**
 * plWeaponPartsInit - set up the model parts for the current work Id.
 *
 * Resets the per-frame state (routine, move word, damage count, hand angles),
 * updates the motion sequence, configures parts 8 and 15-18, and (re)initialises
 * the Kage work with an Id-dependent size. When the model Type is 0xC it also
 * clears the spare parts slots.
 */
void plWeaponPartsInit(u8 *arg0) {
    s32 half_z;
    s32 half_x;
    u8 id;
    PartsW *pPartsE;
    PartsW *pPartsF;
    PartsW *pPartsOdd;
    PartsW *pParts;

    ((EmWork *) arg0)->Routine_0 = 1;
    ((EmWork *) arg0)->unk1D0 = 0;
    ((EmWork *) arg0)->unk1CC = 0;
    ((EmWork *) arg0)->unk1C8 = 0;
    ((EmWork *) arg0)->Damage_cnt = 0;
    ((EmWork *) arg0)->unk1B4 = arg0;
    ((EmWork *) arg0)->unk1B8 = arg0;
    ((EmWork *) arg0)->Move = 2;
    updateMotionSequence(arg0, ((EmWork *) arg0)->unk180, ((EmWork *) arg0)->unk184, 0x100);
    half_x = 0x1F4;
    pParts = ((EmWork *) arg0)->pSin_parts_ptr;
    { }
    ((EmWork *) arg0)->unk1C1 = 8;
    ((EmWork *) arg0)->unk1C0 = 0;
    pParts[8].Free.h[2] = 0x60;
    pParts[8].Free.h[3] = 0x60;
    pParts[8].Free.h[4] = 0x200;
    pParts[8].Free.h[0] = 0;
    pParts[8].Free.h[1] = 0;
    pParts[8].Free.h[5] = 0x138;
    id = ((EmWork *) arg0)->Id;
    half_z = 0x258;
    if ((id == 1) || (id == 3) || (id == 5) || (id == 7) || (id == 9)) {
        half_x = 0x1A4;
        half_z = 0x208;
        ((EmWork *) arg0)->unk98 = -0x546;
        ((EmWork *) arg0)->unk9A = 0x15E;
        ((EmWork *) arg0)->unk9E = 0x546;
        ((EmWork *) arg0)->unk9C = 0x15E;
        ((EmWork *) arg0)->unk90 = 0x15E;
        ((EmWork *) arg0)->unk92 = 0x15E;
    }
    if (((EmWork *) arg0)->Id == 0xE) {
        pPartsE = ((EmWork *) arg0)->pSin_parts_ptr;
        ((EmWork *) arg0)->unk98 = -0x546;
        ((EmWork *) arg0)->unk9A = 0x15E;
        ((EmWork *) arg0)->unk9E = 0x546;
        ((EmWork *) arg0)->unk9C = 0x15E;
        ((EmWork *) arg0)->unk90 = 0x15E;
        ((EmWork *) arg0)->unk92 = 0x15E;
        pPartsE[15].Be_flg = 0;
        if (isEventFlagSet((s32) &gSysEventFlg, 0x50) != 0) {
            pPartsE[15].Be_flg = 1;
        }
        half_x = 0x1A4;
        half_z = 0x208;
        pPartsE[15].pSuper = (void *) ((u8 *) pPartsE + 0x48);
        pPartsE[15].Pos_x = 0x42;
        pPartsE[15].pOya_parts = pPartsE;
        pPartsE[15].Pos_y = -0x28E;
        pPartsE[15].Pos_z = 0;
        pPartsE[15].unk68 = 0;
        pPartsE[15].unk6A = 0;
        pPartsE[15].unk6C = 0;
        pPartsE[15].Free.h[0] = 0;
        pPartsE[15].Free.h[1] = 0;
    }
    if (((EmWork *) arg0)->Id == 0xF) {
        pPartsF = ((EmWork *) arg0)->pSin_parts_ptr;
        ((EmWork *) arg0)->unk98 = -0x32A;
        ((EmWork *) arg0)->unk9A = 0xFA;
        ((EmWork *) arg0)->unk9E = 0x32A;
        ((EmWork *) arg0)->unk9C = 0xFA;
        ((EmWork *) arg0)->unk90 = 0xFA;
        ((EmWork *) arg0)->unk92 = 0xFA;
        pPartsF[15].Be_flg = 0;
        pPartsF[15].pSuper = (void *) ((u8 *) pPartsF + 0x48);
        pPartsF[15].Pos_x = 8;
        pPartsF[15].pOya_parts = pPartsF;
        pPartsF[15].Pos_y = -0x1AD;
        pPartsF[15].Pos_z = 0;
        pPartsF[15].unk68 = 0;
        pPartsF[15].unk6A = 0;
        pPartsF[15].unk6C = 0;
        pPartsF[15].Free.h[0] = 0;
        pPartsF[15].Free.h[1] = 0;
        pPartsF[15].Be_flg |= 0x40;
        if (isEventFlagSet((s32) &Common_flg, 0xFF) != 0) {
            pPartsF[15].Be_flg |= 1;
        }
        half_x = 0x172;
        half_z = 0x1CC;
    }
    if ((((EmWork *) arg0)->Id == 1) || (((EmWork *) arg0)->Id == 3) || (((EmWork *) arg0)->Id == 5) || (((EmWork *) arg0)->Id == 7) || (((EmWork *) arg0)->Id == 9)) {
        pPartsOdd = ((EmWork *) arg0)->pSin_parts_ptr;
        pPartsOdd[15].Pos_x = -0x28;
        pPartsOdd[15].Pos_y = -0x170;
        pPartsOdd[16].Pos_x = -0x30;
        pPartsOdd[16].Pos_y = -0x20;
        pPartsOdd[17].Pos_x = -0x5B;
        pPartsOdd[17].Pos_y = 0x61;
        pPartsOdd[18].Pos_x = -1;
        pPartsOdd[18].Pos_y = 0x7F;
        pPartsOdd[15].Pos_z = 0;
        pPartsOdd[15].Free.h[0] = 0;
        pPartsOdd[15].Free.h[1] = 0;
        pPartsOdd[15].unk6A = 0;
        pPartsOdd[16].Pos_z = 0;
        pPartsOdd[16].Free.h[0] = 0;
        pPartsOdd[16].Free.h[1] = 0;
        pPartsOdd[16].unk6A = 0;
        pPartsOdd[17].Pos_z = 0;
        pPartsOdd[17].Free.h[0] = 0;
        pPartsOdd[17].Free.h[1] = 0;
        pPartsOdd[17].unk6A = 0;
        pPartsOdd[18].Pos_z = 0;
        pPartsOdd[18].Free.h[0] = 0;
        pPartsOdd[18].Free.h[1] = 0;
        pPartsOdd[18].unk6A = 0;
        pPartsOdd[15].Be_flg |= 0x41;
        pPartsOdd[16].Be_flg |= 0x41;
        pPartsOdd[17].Be_flg |= 0x41;
        pPartsOdd[18].Be_flg |= 0x41;
    }
    if (!(D_800CE61A & 1)) {
        initKageWork9((u8 *) &((EmWork *) arg0)->pKage_work, 0, half_x | (half_z << 0x10), 0, (void *) ((u8 *) ((EmWork *) arg0)->pSin_parts_ptr + 0x5C));
    }
    if ((((EmWork *) arg0)->Type & 0xFFF) == 0xC) {
        plResetWeaponSinParts(arg0);
    }
}
