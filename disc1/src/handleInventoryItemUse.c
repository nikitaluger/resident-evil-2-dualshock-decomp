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

s32 isEventFlagSet(u32 *arg0, s32 arg1);
void mojiSetMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setItemWork();
void drawItemIcon();
extern u8 gGame[];
extern u8 gStatus[];
extern s32 gCommonFlg;
extern u8 gMessageFlags;

typedef struct {
    u8 pad0[0x8854];
    u8 item0;
} SSaveField;

/**
 * Handles the status-menu action for the currently selected inventory item, equipping selectable items
 * or applying recovery-item healing/status effects and related messages.
 */
void handleInventoryItemUse(void) {
    register s8 *pSt = (s8 *)gStatus;
    register s32 item_id;
    s8 *pSave = (s8 *)gGame;

    (*(u8 *)((s8 *)pSt + 0x16)) = 0;
if (((SSaveField *)(pSave + ((*(u8 *)((s8 *)pSt + 0xC)) + ((*(u8 *)((s8 *)pSt + 0xC)) * 3))))->item0 < 0x14) {
        (*(u8 *)((s8 *)pSt + 2)) = 4;
        (*(u8 *)((s8 *)pSt + 3)) = 0;
        if ((*(u8 *)((s8 *)pSt + 8)) == (*(u8 *)((s8 *)pSt + 0xC))) {
            (*(u8 *)((s8 *)pSt + 8)) = 0x80;
            (*(u8 *)((s8 *)pSt + 0xA)) = 0;
        } else {
            (*(u8 *)((s8 *)pSt + 8)) = (*(u8 *)((s8 *)pSt + 0xC));
            (*(u8 *)((s8 *)pSt + 0xA)) = (*(u8 *)((s8 *)(pSave + ((*(u8 *)((s8 *)pSt + 0xC)) + ((*(u8 *)((s8 *)pSt + 0xC)) * 3))) + 0x8854));
        }
    } else {
        switch ((*(u8 *)((s8 *)pSt + 4))) {
        case 0:
            if ((u32)(item_id = (*(u8 *)((s8 *)(pSave + ((*(u8 *)((s8 *)pSt + 0xC)) << 2)) + 0x8854))) < 0x1E) {
                mojiSetMessage(0xAF0010, 0xE400, 5, 0);
                (*(u8 *)((s8 *)pSt + 4)) = 1;
                break;
            }
            item_id -= 0x23;
            switch (item_id) {
            case 0:
                (*(u16 *)((s8 *)pSave + 0x84DA))++;
                (*(s16 *)((s8 *)pSt + 0xE00)) = (*(s16 *)((s8 *)pSave + 0x3B72));
            recover:
                (*(u8 *)((s8 *)pSt + 0x62)) = 1;
                (*(u8 *)((s8 *)pSt + 4)) = 4;
                break;
            case 3:
                (*(s16 *)((s8 *)pSt + 0xE00)) = (*(s16 *)((s8 *)pSave + 0x3B72)) >> 2;
                goto recover;
            case 5:
                (*(s16 *)((s8 *)pSt + 0xE00)) = 0;
                (*(s16 *)((s8 *)pSave + 0x3C28)) = 0;
                (*(u8 *)((s8 *)pSt + 0x62)) = 2;
                (*(u8 *)((s8 *)pSt + 4)) = 4;
                break;
            case 6:
                (*(s16 *)((s8 *)pSt + 0xE00)) = (*(s16 *)((s8 *)pSave + 0x3B72)) >> 1;
                goto recover;
            case 8:
                (*(s16 *)((s8 *)pSt + 0xE00)) = (*(s16 *)((s8 *)pSave + 0x3B72)) >> 2;
                goto recover_cure;
            case 7:
            case 9:
                (*(s16 *)((s8 *)pSt + 0xE00)) = (*(s16 *)((s8 *)pSave + 0x3B72));
                goto recover;
            case 10:
                (*(s16 *)((s8 *)pSt + 0xE00)) = (*(s16 *)((s8 *)pSave + 0x3B72)) >> 1;
                goto recover_cure;
            case 11:
                (*(s16 *)((s8 *)pSt + 0xE00)) = (*(s16 *)((s8 *)pSave + 0x3B72));
            recover_cure:
                (*(s16 *)((s8 *)pSave + 0x3C28)) = 0;
                (*(u8 *)((s8 *)pSt + 0x62)) = 3;
                (*(u8 *)((s8 *)pSt + 4)) = 4;
                break;
            default:
                if (isEventFlagSet((u32 *)&gCommonFlg, (*(u8 *)((s8 *)(pSave + ((*(u8 *)((s8 *)pSt + 0xC)) << 2)) + 0x8854))) != 0) {
                    (*(u8 *)((s8 *)pSt + 4)) = 3;
                    break;
                } else {
                    mojiSetMessage(0xAF0010, 0xE400, 7, 0);
                    (*(u8 *)((s8 *)pSt + 4)) = 1;
                }
            }
            break;
        case 1:
            if ((gMessageFlags & 0x80) == 0) {
                (*(u8 *)((s8 *)pSt + 2)) = 4;
                (*(u8 *)((s8 *)pSt + 3)) = 0;
            }
            break;
        case 2:
            setItemWork((*(u8 *)((s8 *)pSt + 0xC)), 0, 0, 0);
            drawItemIcon(((*(u8 *)((s8 *)pSt + 0xC)) >> 1) + (*(u8 *)((s8 *)pSt + 0xC)));
            (*(u8 *)((s8 *)pSt + 3)) = 1;
            (*(u8 *)((s8 *)pSt + 4)) = 2;
            (*(u8 *)((s8 *)pSt + 6)) = 0;
            (*(u8 *)((s8 *)pSt + 5)) = 0;
            break;
        case 3:
            (*(u16 *)((s8 *)pSave + 0x8608)) = (*(u8 *)((s8 *)(pSave + ((*(u8 *)((s8 *)pSt + 0xC)) << 2)) + 0x8854));
            (*(u8 *)((s8 *)pSt + 1)) = 0;
            break;
        case 4:
            if ((*(s8 *)((s8 *)pSt + 0x62)) == 0) {
                (*(u8 *)((s8 *)pSt + 4)) = 2;
                (*(u16 *)((s8 *)pSave + 0x3B64)) &= 0xEFFF;
                (*(s16 *)((s8 *)pSave + 0x3B66)) += (*(s16 *)((s8 *)pSt + 0xE00));
                if ((*(s16 *)((s8 *)pSave + 0x3B66)) >= (*(s16 *)((s8 *)pSave + 0x3B72))) {
                    (*(s16 *)((s8 *)pSave + 0x3B66)) = (*(s16 *)((s8 *)pSave + 0x3B72));
                }
            }
            break;
        }
    }
}
