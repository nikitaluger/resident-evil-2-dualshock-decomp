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

s32 startCdXaPlayback();
s32 padVibSet0();
s32 padVibFadeSet();
extern s32 gSystemFlg;
extern s32 gGameStatusFlags;
extern s32 gStopFlags[];
extern s8 gNextCutNo;
extern void *pPlayerEnemy;
extern u16 gCutNo;
extern s32 updateTitleLogo;

/* Death-demo work area (ovl_diedemo). The fade phase (dieDemoUpdate) and the
 * camera phase (updateDieDemoCamera) reuse the same words; the names here follow
 * the fade phase, which is what this first step initializes. */
typedef struct {
    u8 pad0[8];
    u8 enemyIds[16];          /* 0x08: enemy type per death cut (0xFF = none) */
    u8 pad18[0x1B4 - 0x18];
    s16 fadeAdd;              /* 0x1B4: fade speed added to fadeCtr each frame */
    s16 cutNo;                /* 0x1B6: current death-demo cut number */
    s16 fadeCtr;              /* 0x1B8: accumulated fade step */
    s16 fadeLevel;            /* 0x1BA: fade level, ramps up to 0x7FFF */
    u8 pad1BC[0x1E8 - 0x1BC];
    s8 fadeStep;              /* 0x1E8: fade sub-step / camera target flag */
    s8 sndTransFlg;           /* 0x1E9: set once the death-demo sound bank is loaded */
    s16 fadeAddStep;          /* 0x1EA: per-frame increase of fadeAdd (camera eye Y step) */
    u16 waitCtr;              /* 0x1EC: frames left before the cut advances */
} DieDemoWork;
extern DieDemoWork dieDemo;

/* Enemy work header used here: type id at +8, status flags at +0x10E. */
typedef struct {
    u8 pad0[8];
    u8 id;                    /* 0x08: enemy type */
    u8 pad9[0x105];
    u16 flags;                /* 0x10E: enemy status flags */
} DieDemoEnemy;

/**
 * First step of the death demo (game-over camera sequence): resets the fade work,
 * and for a blood death looks up the cut entry of the enemy that killed the player
 * and loads its wait time. It then freezes the game, plays the death XA and the
 * controller vibration, and advances the cut number.
 */
void initDieDemo(void) {
    u32 systemFlags;
    u8 enemyId;
    s8 enemyIndex;
    DieDemoEnemy *pEnemy;

    dieDemo.fadeLevel = 0x400;
    dieDemo.fadeAdd = 0;
    dieDemo.fadeCtr = 0;
    dieDemo.fadeStep = 0;
    dieDemo.fadeAddStep = 0;
    dieDemo.sndTransFlg = 0;
    enemyIndex = 14;

    if ((gSystemFlg & 0x100) != 0) {
        pEnemy = (DieDemoEnemy *) pPlayerEnemy;
        enemyId = pEnemy->id;
        if ((enemyId == 52) && ((pEnemy->flags & 1) == 0)) {
            enemyIndex = 15;
        } else if (enemyId < 32) {
            enemyIndex = 1;
        } else {
            if (enemyId == 57) {
                enemyId = 46;
            }
            while (M2C_FIELD(&dieDemo, u8 *, 8 + enemyIndex) != enemyId) {
                if (enemyIndex <= 0) {
                    break;
                }
                enemyIndex--;
            }
        }
        dieDemo.waitCtr = M2C_FIELD(&updateTitleLogo, u16 *, 0x44 + enemyIndex * 2);
    }

    (*(s32 *)((0 << 2) + (u8 *)gStopFlags)) |= 0x02000000;
    gGameStatusFlags |= 0x140;
    gNextCutNo = (s8)gCutNo;
    if ((gSystemFlg & 4) != 0) {
        startCdXaPlayback(1, 0);
        gGameStatusFlags |= 0x20;
        padVibSet0(5, 5);
        padVibSet0(5, 0xF);
        padVibSet0(0xA, 0x19);
        padVibFadeSet(40, 200, 250, 5);
    } else {
        gGameStatusFlags &= ~0x8000000;
    }

    systemFlags = gSystemFlg;
    if ((systemFlags & 0x800) != 0) {
        if ((systemFlags & 0x100) != 0) {
            dieDemo.cutNo++;
        } else {
            dieDemo.cutNo += 2;
        }
    } else {
        dieDemo.cutNo += 2;
    }
}
