/* identical to func_80047C6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
typedef struct {
    u8 pad000[6];
    u16 f006;
    u8 pad008[0x30];
    u8 buf38[0x3E];
    u16 f076;
    u8 pad078[0x94];
    s16 f10C;
    u16 f10E;
    u8 pad110[0x34];
    u16 f144;
    u8 pad146[6];
    s32 f14C;
    u8 pad150[4];
    u16 f154;
    u8 pad156[0x15];
    u8 f16B;
    u8 pad16C[0x2C];
    void *f198;
    u8 pad19C[0x26];
    s16 f1C2;
} S47C6C;

typedef struct { s16 h[5]; } T10;

extern s16 D_8001106C[];
extern s16 D_80011078[];
extern u32 gItemIdActionRoutineTable[];
extern u32 gItemIdAttackEffectRoutineTable[];
extern u8 gGunJtgIndexTable[];
extern u8 D_800A6E8E[];
extern u8 gPlWeaponAtkTbl[];
extern s32 gKeyTrigger;

void checkHandAim(void *arg0, s32 arg1, s16 arg2);
void setPlayerWeaponShapeFlag(void *, void *);
void processWeaponAttackHit(void *, s32, void *);
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 soundEffect(u32 arg0, void *arg1);
void padVibFadeSet(int arg0, int arg1, int arg2, int arg3);
s32 checkItemAvailable(u32 arg0);
s32 checkEquipItemSlot(void);
void spawnActorParticleBurst(void *arg0);
s32 checkItemUsable(u32 arg0, s32 arg1);
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);

/**
 * Runs the player's weapon state machine: initializes weapon animation and sound, advances attack
 * frames, handles aim and trigger transitions, and updates weapon-related flags.
 */
void updatePlayerWeaponState(S47C6C *arg0, u32 arg1, u32 arg2, s32 arg3) {
    s16 sp10[5];
    s16 sp20[5];
    u8 s2;

    *(T10 *)&sp10[0] = *(T10 *)&D_8001106C[0];
    *(T10 *)&sp20[0] = *(T10 *)&D_80011078[0];
    checkHandAim(arg0, *(s32 *)((u8 *)arg0->f198 + 0x9C8), arg0->f10E & 0xFFF);
    s2 = ((u32 *)arg0)[0] >> 29;
    switch (((u8 *)arg0)[7]) {
    case 0:
        arg0->f14C = sp10[arg0->f154 >> 13] + 0x70000;
        ((void (*)(void *))gItemIdActionRoutineTable[arg0->f10E & 0xFFF])(arg0);
        {
            s32 j = (arg0->f10E & 0xFFF) - 2;
            padVibFadeSet(0xA, 0, D_800A6E8E[j * 6], 0);
        }
    case 1:
        ((u8 *)&arg0->f14C)[0] = sp10[arg0->f154 >> 13];
        ((u8 *)&arg0->f14C)[2] = 7;
        {
            s32 off = (arg0->f10E & 0xFFF) * 24;
            u8 *p = &gPlWeaponAtkTbl[gGunJtgIndexTable[s2] * 8];
            setPlayerWeaponShapeFlag(arg0, (void *)(off + (s32)p));
        }
        ((u8 *)arg0)[7] = 2;
        ((u8 *)arg0)[0x16B] = 9;
    case 2:
        if ((arg0->f10E & 0xFFF) == 0xF) {
            if ((((u8 *)&arg0->f14C)[1] % 3) == 0) {
                if (checkItemUsable(0xF, 0) == 0) {
                    ((u8 *)arg0)[7] = 3;
                    return;
                }
            }
        } else if (checkItemUsable(arg0->f10E & 0xFFF, 0) == 0) {
            ((u8 *)arg0)[7] = 3;
            return;
        }
        gActorClimbFlag[0] |= 1;
        {
            s32 off = (arg0->f10E & 0xFFF) * 24;
            u8 *p = &gPlWeaponAtkTbl[gGunJtgIndexTable[s2] * 8];
            processWeaponAttackHit(arg0, (((arg0->f10E & 0xFFF) - 1) << 16) | s2, (void *)(off + (s32)p));
        }
        advanceAnimationFrame((u8 *)arg0, arg1, arg2, 0x200);
        ((void (*)(void *))gItemIdAttackEffectRoutineTable[arg0->f10E & 0xFFF])(arg0);
        if ((arg3 & 0x100) == 0) {
            arg0->f006 = 3;
            return;
        }
        if (arg3 & 0x10) {
            if ((arg0->f154 & 0x8000) == 0) {
                ((u8 *)arg0)[7] = 1;
                arg0->f154 = (arg0->f154 & 0x1FFF) | 0x8000;
                if ((arg0->f10E & 0xFFF) == 0x10) {
                    soundEffect(0x10D0001, arg0->buf38);
                    padVibSet0(4, 0);
                    padVibSet1(5, 0xFA, 0);
                }
                return;
            }
        }
        if (arg3 & 0x20) {
            if ((arg0->f154 & 0x2000) == 0) {
                ((u8 *)arg0)[7] = 1;
                arg0->f154 = (arg0->f154 & 0x1FFF) | 0x2000;
                if ((arg0->f10E & 0xFFF) == 0x10) {
                    soundEffect(0x10D0001, arg0->buf38);
                    padVibSet0(4, 0);
                    padVibSet1(5, 0xFA, 0);
                }
                return;
            }
        }
        if ((arg3 & 0x30) == 0 && (arg0->f154 & 0x4000) == 0) {
            ((u8 *)arg0)[7] = 1;
            arg0->f154 = (arg0->f154 & 0x1FFF) | 0x4000;
            if ((arg0->f10E & 0xFFF) == 0x10) {
                soundEffect(0x10D0001, arg0->buf38);
            }
            return;
        }
        if ((arg3 & 0x40) == 0) {
            ((u8 *)arg0)[7] = 3;
            return;
        }
        if (arg0->f10C != 0 && arg0->f10C < arg0->f1C2 && (((u8 *)&arg0->f14C)[1] & 3) == 0) {
            spawnActorParticleBurst(arg0);
        }
        break;
    case 3:
        arg0->f14C = sp20[arg0->f154 >> 13] + 0x70000;
        ((u8 *)arg0)[7] = 4;
    case 4:
        ((u8 *)arg0)[7] += advanceAnimationFrame((u8 *)arg0, arg1, arg2, 0x200);
        if (arg3 & 0x40) {
            if (checkItemAvailable(arg0->f10E & 0xFFF) != 0) {
                arg0->f006 = 0x102;
                return;
            }
            if (gKeyTrigger & 0x40) {
                if (checkEquipItemSlot() != 0) {
                    arg0->f006 = 4;
                } else {
                    soundEffect(0x1010001, arg0->buf38);
                }
            }
        }
        break;
    case 5:
        arg0->f006 = 1;
        break;
    }
    if (arg3 & 8) {
        arg0->f076 -= 0x20;
    }
    if (arg3 & 2) {
        arg0->f076 += 0x20;
    }
}
