/* identical to func_80062A28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void *memcpy(void *dst, void *src, u32 n);
extern u8 gPlayerStanceYOffset[];
extern u8 gAttackWeaponTable[];
extern u8 gGunJtgIndexTable[];
extern u8 D_800D8CC3[];

void setPlayerWeaponShapeFlag(void *arg0, void *arg1);
s32 espCall(s32 arg0, s32 arg1, void *arg2, void *arg3);
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 processWeaponAttackHit(void *arg0, s32 arg1, void *arg2);
void checkHandAim(void *arg0, s32 arg1, s16 arg2);
void spawnActorParticleBurst(void *arg0);

/**
 * Per-frame update of a player attack action. On its first frame it sets the pose height from the
 * stance table, primes the aim motion and attack collision, spawns a small effect and tags its ESP
 * work slot; every frame it then runs the aim attack check and advances the animation, spawning a
 * water splash when the player stands in water.
 */
void updatePlayerAttackAction(void *pEm, s32 Kan, s32 Seq) {
    s16 stanceYOfs[8];
    s16 espPos[3];
    s16 posY;
    s32 hitRet;
    u32 aimNo;
    u8 savedWorkNo;
    void *espSrc;

    typedef struct { s16 f[5]; } StanceYOfs;
    *(StanceYOfs *)stanceYOfs = *(StanceYOfs *)gPlayerStanceYOffset;
    if (*(u8 *)((u8 *)pEm + 7) == 0) {
        savedWorkNo = *(u8 *)((u8 *)pEm + 8);
        *(u8 *)((u8 *)pEm + 7) = 1;
        *(s32 *)((u8 *)pEm + 0x14C) = (s32)(stanceYOfs[(u16)*(u16 *)((u8 *)pEm + 0x154) >> 0xD] + 0x70000);
        *(u8 *)((u8 *)pEm + 8) = 1;
        checkHandAim(pEm, *(s32 *)((u8 *)*(void **)((u8 *)pEm + 0x198) + 0x9C8), 3);
        *(u8 *)((u8 *)pEm + 8) = savedWorkNo;
        setPlayerWeaponShapeFlag(pEm, (u8 *)gAttackWeaponTable + (gGunJtgIndexTable[(u32)*(u32 *)((u8 *)pEm + 0) >> 0x1D] * 8));
        *(u16 *)((u8 *)pEm + 0x21C) &= 0xBFFF;
        posY = *(s16 *)((u8 *)pEm + 0x10C);
        if (posY != 0) {
            if (posY < *(s16 *)((u8 *)pEm + 0x1C2)) {
                spawnActorParticleBurst(pEm);
            }
        }
        espSrc = (u8 *)*(void **)((u8 *)pEm + 0x198) + 0x7AC;
        espPos[0] = 0x8A;
        espPos[1] = 0x267;
        espPos[2] = 8;
        espCall(0x030A0E00, 0, espSrc, &espPos);
        *(D_800D8CC3 + ((espCall(0x01000E00, 0, espSrc, &espPos) & 0xFF) * 0x7C)) = 1;
    }
    aimNo = (u32)*(u32 *)((u8 *)pEm + 0) >> 0x1D;
    hitRet = processWeaponAttackHit(pEm, aimNo | 0x20000, (u8 *)gAttackWeaponTable + (gGunJtgIndexTable[aimNo] * 8));
    if (hitRet != 0) {
        if (hitRet != 0xFF) {
            *(u16 *)((u8 *)pEm + 0x21C) |= 0x4000;
        }
    }
    if (advanceAnimationFrame((u8 *)pEm, (u32)Kan, (u32)Seq, 0x200) != 0) {
        *(s16 *)((u8 *)pEm + 6) = 1;
    }
}
