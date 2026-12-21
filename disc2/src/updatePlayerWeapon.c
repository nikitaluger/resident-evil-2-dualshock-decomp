/* identical to func_800487D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_UNALIGNED32(expr) (*(u32 *)(void *)&(expr))
#endif

typedef struct { s16 h[5]; } S11010;

u32 advanceAnimationFrame(u8 *, u32, u32, u32);
void func_80041070(void *, void *);
void startPadVibration(u8 *);
s32 checkBitFlag(s32, u32);
M2C_UNK spawnGunFlashEffect(u8 *, void *);
M2C_UNK func_800410A4(u8 *, s32, void *);
M2C_UNK checkHandAim(u8 *, s32, s32);
M2C_UNK spawnActorParticleBurst(u8 *);
s32 checkItemAvailable(s32);
M2C_UNK checkItemUsable(s32, M2C_UNK);
extern S11010 D_80011010;
extern u8 D_800A68A4[];
typedef struct { u8 f0; u8 pad[2]; } Row_D_800A6D7A;
extern Row_D_800A6D7A D_800A6D36[];
extern u8 D_800A6F48[];
extern s32 D_800A6F4C[];
extern s32 D_800A6F98[];
extern M2C_UNK D_800D480C;
extern u16 gActorClimbFlag[];

/**
 * Per-frame update of the player's aim/weapon motion. On the first frame it picks the aim motion for
 * the current aim state and sets up the weapon's motion and muzzle flash; every frame it then runs the
 * weapon hit check, turns the player from the key input and advances the animation, playing impact and
 * water-splash effects and returning to aim-ready when the motion ends or the aim key is released.
 */
void updatePlayerWeapon(u8 *pEm, u32 Kan, u32 Seq, s32 Key) {
    s16 mv_tbl[5];
    s16 water;
    s32 jtg_no;
    u8 aim_no;
    u8 move_cnt;
    s32 weapon_no;

    *(S11010 *)mv_tbl = D_80011010;
    if (M2C_FIELD(pEm, u8 *, 7) == 0) {
        M2C_FIELD(pEm, u8 *, 7) = 1U;
        M2C_FIELD(pEm, s32 *, 0x14C) = (s32) ((&mv_tbl[0])[(u16) M2C_FIELD(pEm, u16 *, 0x154) >> 0xD] + 0x70000);
        gActorClimbFlag[0] |= 1;
        ((void (*)(u8*))D_800A6F4C[M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF])(pEm);
        M2C_FIELD(pEm, s32 *, 0x144) = 0;
        M2C_FIELD(pEm, s16 *, 0x148) = 0;
    }
    checkHandAim(pEm, M2C_FIELD(M2C_FIELD(pEm, M2C_UNK **, 0x198), s32 *, 0x9C8), M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF);
    aim_no = M2C_FIELD(pEm, u32 *, 0) >> 0x1D;
    if (checkBitFlag((s32) &D_800D480C, 0x7EU) != 0) {
        if (M2C_FIELD(pEm, u8 *, 0x14D) == 3) {
            M2C_FIELD(pEm, u8 *, 0x14D) = 0xAU;
            M2C_FIELD(pEm, s8 *, 0x14E) = 3;
        }
    }
    if (M2C_FIELD(pEm, u8 *, 0x14D) != 0) {
        if ((M2C_FIELD(pEm, u8 *, 0x14D) == 3) || (M2C_FIELD(pEm, u8 *, 0x14D) == 6)) {
            if (!(Key & 0x40) || (checkItemAvailable(M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) == 0)) {
                M2C_FIELD(pEm, u8 *, 0x14D) = 0xAU;
                M2C_FIELD(pEm, s8 *, 0x14E) = 3;
            } else {
                goto block_12;
            }
        }
    } else {
block_12:
        do {
        func_80041070(pEm, (u8 *)D_800A68A4 + ((M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) * 0x18) + (D_800A6F48[aim_no & 0xFF] * 8));
        } while (0);
        checkItemUsable(M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF, 0);
        spawnGunFlashEffect(pEm, (u8 *) M2C_FIELD(pEm, M2C_UNK **, 0x198) + 0x764);
        startPadVibration(pEm);
    }
    jtg_no = aim_no & 0xFF;
    weapon_no = M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF;
    func_800410A4(pEm, ((weapon_no - 1) << 0x10) | jtg_no, (u8 *)D_800A68A4 + (weapon_no * 0x18) + (D_800A6F48[jtg_no] * 8));
    if (Key & 8) {
        M2C_FIELD(pEm, u16 *, 0x76) = (u16) (M2C_FIELD(pEm, u16 *, 0x76) - 8);
    }
    if (Key & 2) {
        M2C_FIELD(pEm, u16 *, 0x76) = (u16) (M2C_FIELD(pEm, u16 *, 0x76) + 8);
    }
    if (!(Key & 0x100)) {
        if ((D_800A6D36[(M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF) - 1].f0 & 0x7F) < (u8) M2C_FIELD(pEm, u8 *, 0x14D)) {
            M2C_FIELD(pEm, s16 *, 6) = 1;
            M2C_FIELD(pEm, s32 *, 0x144) = 0;
            M2C_FIELD(pEm, s16 *, 0x148) = 0;
            return;
        }
    }
    if (advanceAnimationFrame(pEm, Kan, Seq, 0x200U) != 0) {
        M2C_FIELD(pEm, s16 *, 6) = 1;
        M2C_FIELD(pEm, s32 *, 0x144) = 0;
        M2C_FIELD(pEm, s16 *, 0x148) = 0;
    }
    water = M2C_FIELD(pEm, s16 *, 0x10C);
    if ((water != 0) && (water < M2C_FIELD(pEm, s16 *, 0x1C2))) {
        move_cnt = M2C_FIELD(pEm, u8 *, 0x14D);
        if ((move_cnt < 6U) && (move_cnt & 1)) {
            spawnActorParticleBurst(pEm);
        }
    }
    ((void (*)(u8*))D_800A6F98[M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF])(pEm);
}
