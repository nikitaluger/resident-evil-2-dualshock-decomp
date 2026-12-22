/* identical to func_80048B8C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
typedef struct {
    u8 pad000[6];
    u16 f006;               /* 0x06 */
    u8 pad008[0x30];        /* 0x08 */
    u8 buf38[0x3E];         /* 0x38 */
    u16 f076;               /* 0x76 */
    u8 pad078[0x94];        /* 0x78 */
    s16 f10C;               /* 0x10C */
    u16 f10E;               /* 0x10E */
    u8 pad110[0x34];        /* 0x110 */
    u16 f144;               /* 0x144 */
    u8 pad146[6];           /* 0x146 */
    s32 f14C;               /* 0x14C */
    u8 pad150[4];           /* 0x150 */
    u16 f154;               /* 0x154 */
    u8 pad156[0x6C];        /* 0x156 */
    s16 f1C2;               /* 0x1C2 */
} S480B8C;

extern u32 gItemIdActionRoutineTable[];
extern u32 gItemIdAttackEffectRoutineTable[];
extern u8 gGunJtgIndexTable[];
extern u8 D_800A6E8E[];
extern u8 gPlWeaponAtkTbl[];
extern s32 gKeyTrigger;

void setPlayerWeaponShapeFlag(void *, void *);
void activatePartRotationWork(void *);
void processWeaponAttackHit(void *, s32, void *);
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 soundEffect(u32 arg0, void *arg1);
void padVibFadeSet(int arg0, int arg1, int arg2, int arg3);
s32 checkItemAvailable(u32 arg0);
s32 checkEquipItemSlot(void);
void spawnActorParticleBurst(void *arg0);

/**
 * Runs the player's ready-weapon routine: initializes the weapon draw/ready animation and sound,
 * advances attack frames while checking hits, handles trigger hold/release and reload transitions,
 * and exits back to aim, reload, or idle states.
 */
void updatePlayerWeaponRoutine(S480B8C *player, u32 kan, u32 seq, s32 key) {
    u8 jtgIndex;

    jtgIndex = 2;
    switch (((u8 *)player)[7]) {
    case 0:
        player->f14C = 0x7000A;
        player->f154 |= 0x4000;
        ((void (*)(void *))gItemIdActionRoutineTable[player->f10E & 0xFFF])(player);
        {
            s32 off = (player->f10E & 0xFFF) * 24;
            u8 *p = &gPlWeaponAtkTbl[gGunJtgIndexTable[jtgIndex] * 8];
            setPlayerWeaponShapeFlag(player, (void *)(off + (s32)p));
        }
        ((u8 *)player)[7] = 1;
        soundEffect(0x10B0001, player->buf38);
        {
            s32 j = (player->f10E & 0xFFF) - 2;
            padVibFadeSet(0xF, 0, D_800A6E8E[j * 6], 0);
        }
        activatePartRotationWork(player);
        if (advanceAnimationFrame((u8 *)player, kan, seq, 0x200) != 0) {
            player->f14C = 0x7000B;
            ((u8 *)player)[7] = 2;
        }
        break;
    case 1:
        activatePartRotationWork(player);
        if (advanceAnimationFrame((u8 *)player, kan, seq, 0x200) != 0) {
            player->f14C = 0x7000B;
            ((u8 *)player)[7] = 2;
        }
        break;
    case 2:
        activatePartRotationWork(player);
        gActorClimbFlag[0] |= 1;
        {
            s32 off = (player->f10E & 0xFFF) * 24;
            u8 *p = &gPlWeaponAtkTbl[gGunJtgIndexTable[jtgIndex] * 8];
            processWeaponAttackHit(player, (((player->f10E & 0xFFF) - 1) << 16) | jtgIndex,
                          (void *)(off + (s32)p));
        }
        advanceAnimationFrame((u8 *)player, kan, seq, 0x200);
        ((void (*)(void *))gItemIdAttackEffectRoutineTable[player->f10E & 0xFFF])(player);
        if ((key & 0x100) == 0) {
            player->f006 = 3;
            soundEffect(0x10C0001, player->buf38);
            return;
        }
        if ((key & 0x40) == 0) {
            ((u8 *)player)[7] = 3;
            return;
        }
        if (player->f10C != 0 && player->f10C < player->f1C2 && (((u8 *)&player->f14C)[1] & 3) == 0) {
            spawnActorParticleBurst(player);
        }
        break;
    case 3:
        player->f14C = 0x7000D;
        ((u8 *)player)[7] = 4;
        player->f144 = 0;
        soundEffect(0x10C0001, player->buf38);
    case 4:
        ((u8 *)player)[7] += advanceAnimationFrame((u8 *)player, kan, seq, 0x200);
        if (key & 0x40) {
            if (checkItemAvailable(player->f10E & 0xFFF) != 0) {
                player->f006 = 0x102;
                return;
            }
            if (gKeyTrigger & 0x40) {
                if (checkEquipItemSlot() != 0) {
                    player->f006 = 4;
                } else {
                    soundEffect(0x1010001, player->buf38);
                }
            }
        }
        break;
    case 5:
        player->f006 = 1;
        break;
    }
    if (key & 8) {
        player->f076 -= 8;
    }
    if (key & 2) {
        player->f076 += 8;
    }
}
