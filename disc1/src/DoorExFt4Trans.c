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

M2C_UNK setFadeMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK setFadeEntry(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK addPrimToList(s32, void *);                 /* extern */
extern s32 gOtWork;
extern s16 gDoorFadeLevel[];
extern volatile u16 D_800DCCA2;

/**
 * Draws the full-screen FT4 fade quad for the door transition: it advances the fade counter, derives
 * the alpha, updates the quad's vertex coordinates for the fading state (or sets the final colour once
 * the fade is over) and appends the primitive to the ordering table.
 */
void DoorExFt4Trans(void *arg0) {
    s16 fade;

    if (gDoorFadeLevel[0] >= 0) {
        fade = gDoorFadeLevel[0] - 2;
        gDoorFadeLevel[0] = fade;
        D_800DCCA2 = (u16) ((s32) (fade << 0x10) >> 0x12);
        setFadeMode(0x200, 0, 6, 1);
        setFadeEntry(0, 0x400, 0xFFFFFF, 0);
        M2C_FIELD(arg0, s16 *, 8) = (s16) (0x36 - (u16) gDoorFadeLevel[0]);
        M2C_FIELD(arg0, s16 *, 0xA) = (s16) (0x30 - D_800DCCA2);
        M2C_FIELD(arg0, s16 *, 0x10) = (s16) ((u16) gDoorFadeLevel[0] + 0x109);
        M2C_FIELD(arg0, s16 *, 0x12) = (s16) (0x30 - D_800DCCA2);
        M2C_FIELD(arg0, s16 *, 0x18) = (s16) (0x36 - (u16) gDoorFadeLevel[0]);
        M2C_FIELD(arg0, s16 *, 0x1A) = (s16) (D_800DCCA2 + 0x57);
        M2C_FIELD(arg0, s16 *, 0x20) = (s16) ((u16) gDoorFadeLevel[0] + 0x109);
        M2C_FIELD(arg0, s16 *, 0x22) = (s16) (D_800DCCA2 + 0x57);
    } else {
        setFadeMode(0x200, 0, 7, 1);
        setFadeEntry(0, 0x400, 0xFFFFFF, 0);
        M2C_FIELD(arg0, s32 *, 4) = 0x2C808080;
    }
    addPrimToList(gOtWork + 0x14, arg0);
}
