/* Scratch output for espCall: the effect position/attributes it fills in. */
typedef struct EspWork {
    s16 v[4];
    u8 a;
    u8 b;
    u8 pad[6];
} EspWork;

/* Body-part work reached through EnemyWork.pSinParts.  Only the slots this
 * routine touches are named. */
typedef struct PartsWork {
    s32 unk00;          /* 0x000: flags, bit 7 set here */
    u8 pad04[0x94];
    s32 unk98;          /* 0x098: value/colour pair with unk9C */
    s32 unk9C;          /* 0x09C */
    u8 padA0[0x4C0];
    s32 unk560;         /* 0x560: flags, bit 7 set here */
    u8 pad564[0x44];
    s16 rot5A8[4];      /* 0x5A8: rotation handed to espCall */
    u8 pad5B0[0x48];
    s32 unk5F8;         /* 0x5F8: value/colour pair with unk5FC */
    s32 unk5FC;         /* 0x5FC */
} PartsWork;

typedef struct EnemyWork {
    u8 pad00[6];
    u8 routine2;        /* 0x06: overlay routine state */
    u8 pad07[0x35];
    s32 posY;           /* 0x3C: world position Y */
    u8 pad40[0x36];
    u16 cdirY;          /* 0x76: heading */
    u8 pad78[0xD4];
    u8 moveNo;          /* 0x14C: motion word: motion number */
    u8 moveCnt;         /* 0x14D: frame within the motion */
    u8 hokanFlg;        /* 0x14E */
    u8 mplayFlg;        /* 0x14F */
    u8 pad150[8];
    u16 timer0;         /* 0x158 */
    u8 pad15A[0x10];
    s8 timer2;          /* 0x16A */
    s8 timer3;          /* 0x16B */
    u8 pad16C[0x1C];
    u32 pSub1Kan;       /* 0x188: Kan table of sub-motion 1 */
    u32 pSub1Seq;       /* 0x18C: Seq table of sub-motion 1 */
    u8 pad190[8];
    PartsWork *pSinParts; /* 0x198: body-part work array */
    u8 pad19C[0x24];
    u8 neckFlg;         /* 0x1C0 */
} EnemyWork;

s32 randByte(void);
void calcEnemyPartWorldPos(EnemyWork *, u32, u32, u32);
s32 espCall(s32, s32, s16 *, s16 *);
u32 advanceAnimationFrame(EnemyWork *, u32, u32, u32);

/**
 * Per-frame overlay routine for an enemy hop motion.  State 0 sets up motion
 * 0x0D, a short timer and a neck flag; state 1 lifts the actor by 50 units for
 * six frames and drops it back for six, advances sub-motion 1, and at given
 * motion frames spawns ESP particle effects around a body part (the later
 * frames also flash two parts' light/colour words).
 */
void updateEnemyHopMotion(EnemyWork *pEm) {
    EspWork esp;
    s32 state;
    s32 effectX;
    s32 moveCnt;

    do {
        esp.a = 0xF;
        esp.b = 0x11;
    } while (0);
    state = pEm->routine2;
    if (state == 1) goto body;
    if (state < 2 && state == 0) {
        *(s32 *)&pEm->moveNo = 0xF000D;
        pEm->routine2 = 1;
        pEm->timer0 = 0x800;
        pEm->timer2 = 6;
        pEm->timer3 = 6;
        pEm->neckFlg |= 1;
    } else {
        return;
    }
body:
    if (pEm->timer2 != 0) {
        pEm->timer2--;
        pEm->posY += 0x32;
    }
    if (pEm->timer2 == 0) {
        if (pEm->timer3 != 0) {
            pEm->timer3--;
            pEm->posY -= 0x32;
        }
    }
    pEm->cdirY += pEm->timer0;
    calcEnemyPartWorldPos(pEm, pEm->pSub1Kan, pEm->pSub1Seq, 0);
    pEm->cdirY -= pEm->timer0;
    pEm->routine2 += advanceAnimationFrame(pEm, pEm->pSub1Kan, pEm->pSub1Seq, 0x100);
    moveCnt = pEm->moveCnt;
    if ((u32)(moveCnt - 0x29) < 0x3A && (moveCnt & 1) == 0) {
        PartsWork *p1;
        p1 = pEm->pSinParts;
        esp.v[0] = 0;
        esp.v[1] = 0;
        esp.v[2] = 0;
        effectX = randByte() * 8 + 0x400;
        espCall(effectX, randByte() * 0x10, p1->rot5A8, esp.v);
    }
    if ((u32)(pEm->moveCnt - 0x64) < 5) {
        PartsWork *p2;
        PartsWork *p3;
        PartsWork *p4;
        PartsWork *p5;
        p2 = pEm->pSinParts;
        esp.v[0] = 0;
        esp.v[1] = 0;
        esp.v[2] = 0;
        espCall(0x1000, randByte() * 0x10, p2->rot5A8, esp.v);
        p3 = pEm->pSinParts;
        esp.v[0] = 0;
        esp.v[1] = 0;
        esp.v[2] = 0;
        espCall(0x1400, randByte() * 0x10, p3->rot5A8, esp.v);
        p4 = pEm->pSinParts;
        p4->unk5F8 = 0x40;
        p4->unk5FC = 0x202030;
        p4->unk560 |= 0x80;
        p5 = pEm->pSinParts;
        p5->unk98 = 0x80;
        p5->unk9C = 0x101030;
        p5->unk00 |= 0x80;
    }
}
