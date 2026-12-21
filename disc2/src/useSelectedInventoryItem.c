/* identical to func_8006AFFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 checkBitFlag(u32 *arg0, s32 arg1);
void startMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setInventoryItem();
void clearItemIcon();
extern u8 gGpuWork[];
extern u8 g_statusScreenWork[];
extern s32 D_800CFB98;
extern u8 gItemUseFlags;

typedef struct {
    u8 pad0[0x8854];
    u8 item0;
} SSaveField;

/**
 * Processes the currently selected inventory item: equips weapon-type items or applies
 * healing/mixed-herb effects and triggers the corresponding message/state transitions.
 */
void useSelectedInventoryItem(void) {
    register s8 *fileSt = (s8 *)g_statusScreenWork;
    register s32 itemId;
    s8 *gameWork = (s8 *)gGpuWork;

    (*(u8 *)((s8 *)fileSt + 0x16)) = 0;
if (((SSaveField *)(gameWork + ((*(u8 *)((s8 *)fileSt + 0xC)) + ((*(u8 *)((s8 *)fileSt + 0xC)) * 3))))->item0 < 0x14) {
        (*(u8 *)((s8 *)fileSt + 2)) = 4;
        (*(u8 *)((s8 *)fileSt + 3)) = 0;
        if ((*(u8 *)((s8 *)fileSt + 8)) == (*(u8 *)((s8 *)fileSt + 0xC))) {
            (*(u8 *)((s8 *)fileSt + 8)) = 0x80;
            (*(u8 *)((s8 *)fileSt + 0xA)) = 0;
        } else {
            (*(u8 *)((s8 *)fileSt + 8)) = (*(u8 *)((s8 *)fileSt + 0xC));
            (*(u8 *)((s8 *)fileSt + 0xA)) = (*(u8 *)((s8 *)(gameWork + ((*(u8 *)((s8 *)fileSt + 0xC)) + ((*(u8 *)((s8 *)fileSt + 0xC)) * 3))) + 0x8854));
        }
    } else {
        switch ((*(u8 *)((s8 *)fileSt + 4))) {
        case 0:
            if ((u32)(itemId = (*(u8 *)((s8 *)(gameWork + ((*(u8 *)((s8 *)fileSt + 0xC)) << 2)) + 0x8854))) < 0x1E) {
                startMessage(0xAF0010, 0xE400, 5, 0);
                (*(u8 *)((s8 *)fileSt + 4)) = 1;
                break;
            }
            itemId -= 0x23;
            switch (itemId) {
            case 0:
                (*(u16 *)((s8 *)gameWork + 0x84DA))++;
                (*(s16 *)((s8 *)fileSt + 0xE00)) = (*(s16 *)((s8 *)gameWork + 0x3B72));
            recover:
                (*(u8 *)((s8 *)fileSt + 0x62)) = 1;
                (*(u8 *)((s8 *)fileSt + 4)) = 4;
                break;
            case 3:
                (*(s16 *)((s8 *)fileSt + 0xE00)) = (*(s16 *)((s8 *)gameWork + 0x3B72)) >> 2;
                goto recover;
            case 5:
                (*(s16 *)((s8 *)fileSt + 0xE00)) = 0;
                (*(s16 *)((s8 *)gameWork + 0x3C28)) = 0;
                (*(u8 *)((s8 *)fileSt + 0x62)) = 2;
                (*(u8 *)((s8 *)fileSt + 4)) = 4;
                break;
            case 6:
                (*(s16 *)((s8 *)fileSt + 0xE00)) = (*(s16 *)((s8 *)gameWork + 0x3B72)) >> 1;
                goto recover;
            case 8:
                (*(s16 *)((s8 *)fileSt + 0xE00)) = (*(s16 *)((s8 *)gameWork + 0x3B72)) >> 2;
                goto recover_cure;
            case 7:
            case 9:
                (*(s16 *)((s8 *)fileSt + 0xE00)) = (*(s16 *)((s8 *)gameWork + 0x3B72));
                goto recover;
            case 10:
                (*(s16 *)((s8 *)fileSt + 0xE00)) = (*(s16 *)((s8 *)gameWork + 0x3B72)) >> 1;
                goto recover_cure;
            case 11:
                (*(s16 *)((s8 *)fileSt + 0xE00)) = (*(s16 *)((s8 *)gameWork + 0x3B72));
            recover_cure:
                (*(s16 *)((s8 *)gameWork + 0x3C28)) = 0;
                (*(u8 *)((s8 *)fileSt + 0x62)) = 3;
                (*(u8 *)((s8 *)fileSt + 4)) = 4;
                break;
            default:
                if (checkBitFlag((u32 *)&D_800CFB98, (*(u8 *)((s8 *)(gameWork + ((*(u8 *)((s8 *)fileSt + 0xC)) << 2)) + 0x8854))) != 0) {
                    (*(u8 *)((s8 *)fileSt + 4)) = 3;
                    break;
                } else {
                    startMessage(0xAF0010, 0xE400, 7, 0);
                    (*(u8 *)((s8 *)fileSt + 4)) = 1;
                }
            }
            break;
        case 1:
            if ((gItemUseFlags & 0x80) == 0) {
                (*(u8 *)((s8 *)fileSt + 2)) = 4;
                (*(u8 *)((s8 *)fileSt + 3)) = 0;
            }
            break;
        case 2:
            setInventoryItem((*(u8 *)((s8 *)fileSt + 0xC)), 0, 0, 0);
            clearItemIcon(((*(u8 *)((s8 *)fileSt + 0xC)) >> 1) + (*(u8 *)((s8 *)fileSt + 0xC)));
            (*(u8 *)((s8 *)fileSt + 3)) = 1;
            (*(u8 *)((s8 *)fileSt + 4)) = 2;
            (*(u8 *)((s8 *)fileSt + 6)) = 0;
            (*(u8 *)((s8 *)fileSt + 5)) = 0;
            break;
        case 3:
            (*(u16 *)((s8 *)gameWork + 0x8608)) = (*(u8 *)((s8 *)(gameWork + ((*(u8 *)((s8 *)fileSt + 0xC)) << 2)) + 0x8854));
            (*(u8 *)((s8 *)fileSt + 1)) = 0;
            break;
        case 4:
            if ((*(s8 *)((s8 *)fileSt + 0x62)) == 0) {
                (*(u8 *)((s8 *)fileSt + 4)) = 2;
                (*(u16 *)((s8 *)gameWork + 0x3B64)) &= 0xEFFF;
                (*(s16 *)((s8 *)gameWork + 0x3B66)) += (*(s16 *)((s8 *)fileSt + 0xE00));
                if ((*(s16 *)((s8 *)gameWork + 0x3B66)) >= (*(s16 *)((s8 *)gameWork + 0x3B72))) {
                    (*(s16 *)((s8 *)gameWork + 0x3B66)) = (*(s16 *)((s8 *)gameWork + 0x3B72));
                }
            }
            break;
        }
    }
}
