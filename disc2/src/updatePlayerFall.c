/* identical to func_8003EC70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
typedef union {
    s32 w;
    struct {
        u8 anim;  /* 0x14C: animation sequence index */
        u8 frame; /* 0x14D: frame within the sequence */
        u8 unk02; /* 0x14E */
        u8 unk03; /* 0x14F */
    } b;
} AnimState;

typedef struct Work2 {
    /*0x00*/ s32 flags;
    /*0x04*/ u8 unk04;
    /*0x05*/ s8  unk05;
    /*0x06*/ u8  unk06;
    /*0x07*/ u8  state;
    /*0x08*/ u8  unk08;
    /*0x09*/ u8  unk09;
    /*0x0A*/ u8  pad0A[0x2E];
    /*0x38*/ s32 x;
    /*0x3C*/ s32 y;
    /*0x40*/ s32 z;
    /*0x44*/ u8  pad44[0x56];
    /*0x9A*/ u16 unk9A;
    /*0x9C*/ u8  pad9C[0x6A];
    /*0x106*/ u8 unk106;
    /*0x107*/ u8 pad107[5];
    /*0x10C*/ s16 unk10C;
    /*0x10E*/ u8  pad10E[0xA];
    /*0x118*/ s16 savedX;
    /*0x11A*/ s16 savedZ;
    /*0x11C*/ u8  pad11C[0x28];
    /*0x144*/ s16 unk144;
    /*0x146*/ u8  pad146[2];
    /*0x148*/ s16 unk148;
    /*0x14A*/ u8  pad14A[2];
    /*0x14C*/ AnimState anim;
    /*0x150*/ u8  pad150[8];
    /*0x158*/ u16 fallSpeed;
    /*0x15A*/ u8  pad15A[0x11];
    /*0x16B*/ s8  impactTimer;
    /*0x16C*/ u8  pad16C[0x24];
    /*0x190*/ s32 kan;
    /*0x194*/ s32 seq;
    /*0x198*/ u8  pad198[0x2A];
    /*0x1C2*/ s16 floorHeight;
    /*0x1C4*/ u8  pad1C4[0xF];
    /*0x1D3*/ u8  unk1D3;
    /*0x1D4*/ u8  pad1D4[0x10];
    /*0x1E4*/ void *contactObject;
} Work2;

typedef struct Om {
    /*0x00*/ s32 flags;
    /*0x04*/ u8  pad04[0x84];
    /*0x88*/ s32 unk88;
    /*0x8C*/ u8  pad8C[0x12];
    /*0x9E*/ u16 unk9E;
    /*0xA0*/ u8  padA0[0x1F8 - 0xA0];
} Om;

typedef struct OmSub {
    /*0x00*/ s32 unk00;
    /*0x04*/ u8  pad04[0x12];
    /*0x16*/ u16 unk16;
    /*0x18*/ u8 pad18[0x1F8 - 0x18];
} OmSub;

extern u8 gGameStatusFlag[];
extern u8  gPlayerWork;
extern u8  gObjectModelWork[];
extern void * g_objModelWorkTop[3];

void moveActorByVelocity(void *arg0, s32 arg1);
u32 advanceAnimationFrame(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void omaSetAt(Om *pOm);
s32 checkOmAtdOverlap(s32 *arg0, Om *arg1, u32 arg2, s32 arg3);
s32 scaCheckCollision(s32 *arg0, u32 arg1, s32 arg2, s32 arg3);
void clampActorToBox(void *arg0, void *arg1, u32 arg2, u32 arg3);
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void spawnActorParticleBurst(Work2 *arg0);
void playFootstepSound();

/**
 * Player fall/landing action state machine: plays the step-off motion, then
 * accelerates the player downward until the floor is reached, pushing the
 * player out of any object it overlaps on the way. On landing it snaps to the
 * floor, plays the footstep and impact sound effects, spawns impact particles
 * and returns the action state to idle.
 */
void updatePlayerFall(Work2 *pPlayer) {
    OmSub *pSub;
    Om *pObj;

    switch (pPlayer->state) {
    case 0:
        pPlayer->state = 1;
        pPlayer->anim.w = 0x70007;
        pPlayer->flags |= 4;
    case 1:
        pPlayer->state += advanceAnimationFrame((u8 *)pPlayer, pPlayer->kan, pPlayer->seq, 0x200);
        if (pPlayer->unk08 != 0xF) {
            if (pPlayer->anim.b.frame != 0x0E) return;
        } else {
            if (pPlayer->anim.b.frame != 0x1A) return;
        }
        pPlayer->state = 2;
        return;
    case 2:
        pPlayer->state = 3;
        pPlayer->anim.w = 8;
        pPlayer->unk144 = 1000;
        *(volatile u16 *)&pPlayer->fallSpeed = 0;
        pPlayer->fallSpeed = 5;
        pPlayer->unk1D3 |= 0x80;
        pPlayer->y += 0x226;
        if (pPlayer->unk08 == 0xF) {
            pPlayer->unk144 = 0x258;
            pPlayer->fallSpeed = 3;
            pPlayer->y -= 0x190;
        }
        pPlayer->unk148 = 0;
        moveActorByVelocity(pPlayer, 0);
        pPlayer->unk106--;
        pPlayer->impactTimer = 0;
        pPlayer->savedX = pPlayer->x;
        pPlayer->savedZ = pPlayer->z;
    case 3:
        {
            s16 speed = pPlayer->fallSpeed;
            pPlayer->fallSpeed = speed + 1;
            pPlayer->y += speed * 30;
        }
        pPlayer->floorHeight = scaCheckCollision(&pPlayer->x, pPlayer->unk9A, 0x8000, 0);
        pPlayer->unk106 = pPlayer->y / -1800;
        for (pObj = (Om *)gObjectModelWork;
             pObj < (Om *)g_objModelWorkTop[0]; pObj++) {
            pSub = (OmSub *)((u8 *)pObj + 0x88);
            if (pObj->flags & 1) {
                if (!(pObj->flags & 2)) {
                    omaSetAt(pObj);
                    if (checkOmAtdOverlap(&pPlayer->x, pObj, pPlayer->unk9A, 0)) {
                        if (pPlayer->floorHeight == pSub->unk00 - pSub->unk16) {
                            pPlayer->contactObject = pObj;
                            break;
                        }
                    }
                }
            }
        }
        if (pPlayer->contactObject) {
            clampActorToBox(&gPlayerWork, pPlayer->contactObject, pPlayer->unk09 << 8, 0x30);
        }
        advanceAnimationFrame((u8 *)pPlayer, pPlayer->kan, pPlayer->seq, 0x200);
        if (pPlayer->unk10C < pPlayer->floorHeight && pPlayer->impactTimer == 0) {
            pPlayer->impactTimer = -0x7B;
        }
        if (pPlayer->impactTimer & 0x7F) {
            pPlayer->impactTimer--;
            spawnActorParticleBurst(pPlayer);
        }
        if (pPlayer->floorHeight - 0x12C < pPlayer->y) {
            pPlayer->state = 4;
            padVibSet0(1, 0);
            padVibSet1(6, 0x96, 0);
        }
        break;
    case 4:
        pPlayer->state = 5;
        pPlayer->anim.b.anim = 9;
        if ((pPlayer->unk06 & 0xC) >= 5) pPlayer->anim.b.anim = 7;
        pPlayer->anim.b.frame = 4;
        pPlayer->anim.b.unk02 = 7;
        pPlayer->y = pPlayer->floorHeight;
        pPlayer->unk1D3 &= 0x7F;
        pPlayer->flags &= ~4;
        playFootstepSound(1, 4, pPlayer);
        gActorClimbFlag[0] |= 4;
    case 5:
        if (pPlayer->anim.b.frame == 6) {
            playFootstepSound(1, 7, pPlayer);
        }
        pPlayer->unk106 = pPlayer->y / -1800;
        if (pPlayer->contactObject) {
            clampActorToBox(&gPlayerWork, pPlayer->contactObject, pPlayer->unk09 << 8, 0x30);
        }
        pPlayer->state += advanceAnimationFrame((u8 *)pPlayer, pPlayer->kan, pPlayer->seq, 0x200);
        break;
    case 6:
        {
            s32 *pFlags = gGameStatusFlag;
            *pFlags &= ~0x40;
            if (pPlayer->contactObject) {
                clampActorToBox((void *)(pFlags + 8), pPlayer->contactObject, pPlayer->unk09 << 8, 0x3E8);
            }
        }
        pPlayer->unk05 = 0;
        pPlayer->unk06 = 0;
        pPlayer->state = 0;
        break;
    }
}
