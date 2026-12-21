/* identical to func_80034BA8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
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

M2C_UNK fadeSet(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fadeAdjust(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK addPrimitive(s32, void *);                 /* extern */
extern s32 g_pOt0;
extern s16 gDoorExFt4Timer[];
extern volatile u16 gDoorExFt4TimerQ;

/**
 * Builds the four-corner screen quad used by the door-EX clear-time display. While its countdown is
 * positive the quad shrinks and the fade layer is set to a partial fade; once it runs out a flat dark
 * fill is used instead. The primitive is then linked into the display ordering table.
 */
void doorExFt4Trans(void *pPrim) {
    s16 step;

    if (gDoorExFt4Timer[0] >= 0) {
        step = gDoorExFt4Timer[0] - 2;
        gDoorExFt4Timer[0] = step;
        gDoorExFt4TimerQ = (u16) ((s32) (step << 0x10) >> 0x12);
        fadeSet(0x200, 0, 6, 1);
        fadeAdjust(0, 0x400, 0xFFFFFF, 0);
        M2C_FIELD(pPrim, s16 *, 8) = (s16) (0x36 - (u16) gDoorExFt4Timer[0]);
        M2C_FIELD(pPrim, s16 *, 0xA) = (s16) (0x30 - gDoorExFt4TimerQ);
        M2C_FIELD(pPrim, s16 *, 0x10) = (s16) ((u16) gDoorExFt4Timer[0] + 0x109);
        M2C_FIELD(pPrim, s16 *, 0x12) = (s16) (0x30 - gDoorExFt4TimerQ);
        M2C_FIELD(pPrim, s16 *, 0x18) = (s16) (0x36 - (u16) gDoorExFt4Timer[0]);
        M2C_FIELD(pPrim, s16 *, 0x1A) = (s16) (gDoorExFt4TimerQ + 0x57);
        M2C_FIELD(pPrim, s16 *, 0x20) = (s16) ((u16) gDoorExFt4Timer[0] + 0x109);
        M2C_FIELD(pPrim, s16 *, 0x22) = (s16) (gDoorExFt4TimerQ + 0x57);
    } else {
        fadeSet(0x200, 0, 7, 1);
        fadeAdjust(0, 0x400, 0xFFFFFF, 0);
        M2C_FIELD(pPrim, s32 *, 4) = 0x2C808080;
    }
    addPrimitive(g_pOt0 + 0x14, pPrim);
}
