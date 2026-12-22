/* adapted from similar verified C in initDiedemoCamera in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

s32 xaPlaySegment();
s32 padVibSet0();
s32 padVibFadeSet();
extern s32 gSysFlag;
extern s32 gGameStatusFlag;
extern s32 gSysFlags[];
extern s8 gCurCutId;
extern void *gPlayerPtr;
extern u16 gViewIndex;
extern s32 gDiedemoCutTableBase;

typedef struct {
    char pad0[0x1B4];
    s16 m1B4;
    s16 m1B6;
    s16 m1B8;
    s16 m1BA;
    char pad1BC[0x2C];
    s8 m1E8;
    s8 m1E9;
    s16 m1EA;
    u16 m1EC;
} Rec_func_80190118_func_801936BC;
extern Rec_func_80190118_func_801936BC gDiedemoCamera;
typedef struct {
    char pad0[0x8];
    u8 m8;
    char pad9[0x105];
    u16 m10E;
} Rec_func_80190118_pEnem;

/**
 * Initializes the death-demo camera state: resets the orientation and orbit fields, picks the
 * camera-cut index for the current enemy type (special-casing a few enemy ids), stores the matching
 * per-enemy table value, sets the demo system/status flags, starts the XA segment when requested, and
 * advances the demo timer. One entry of the diedemo handler table.
 */
void initDiedemoCamera(void) {
    u32 sysFlags;
    u8 enemyId;
    s8 idIndex;
    u8 *pEnem;

    gDiedemoCamera.m1BA = 0x400;
    gDiedemoCamera.m1B4 = 0;
    gDiedemoCamera.m1B8 = 0;
    gDiedemoCamera.m1E8 = 0;
    gDiedemoCamera.m1EA = 0;
    gDiedemoCamera.m1E9 = 0;
    idIndex = 14;

    if ((gSysFlag & 0x100) != 0) {
        pEnem = (u8 *)gPlayerPtr;
        enemyId = (((Rec_func_80190118_pEnem *) pEnem)->m8);
        if ((enemyId == 52) && (((((Rec_func_80190118_pEnem *) pEnem)->m10E) & 1) == 0)) {
            idIndex = 15;
        } else if (enemyId < 32) {
            idIndex = 1;
        } else {
            if (enemyId == 57) {
                enemyId = 46;
            }
            while (M2C_FIELD(&gDiedemoCamera, u8 *, 8 + idIndex) != enemyId) {
                if (idIndex <= 0) {
                    break;
                }
                idIndex--;
            }
        }
        gDiedemoCamera.m1EC = M2C_FIELD(&gDiedemoCutTableBase, u16 *, 0x44 + idIndex * 2);
    }

    (*(s32 *)((0 << 2) + (u8 *)gSysFlags)) |= 0x02000000;
    gGameStatusFlag |= 0x140;
    gCurCutId = (s8)gViewIndex;
    if ((gSysFlag & 4) != 0) {
        xaPlaySegment(1, 0);
        gGameStatusFlag |= 0x20;
        padVibSet0(5, 5);
        padVibSet0(5, 0xF);
        padVibSet0(0xA, 0x19);
        padVibFadeSet(40, 200, 250, 5);
    } else {
        gGameStatusFlag &= ~0x8000000;
    }

    sysFlags = gSysFlag;
    if ((sysFlags & 0x800) != 0) {
        if ((sysFlags & 0x100) != 0) {
            gDiedemoCamera.m1B6++;
        } else {
            gDiedemoCamera.m1B6 += 2;
        }
    } else {
        gDiedemoCamera.m1B6 += 2;
    }
}
