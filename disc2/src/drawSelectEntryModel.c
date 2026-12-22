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

void RotMatrix(void *arg0, void *arg1);
void buildLookAtMatrix(void *arg0, void *arg1);
void setGeomOffset(s32 arg0, s32 arg1);
void setGeomScreen(s32 arg0);
void updatePartsTransform(void *arg0, void *arg1, s32 arg2, void *arg3);
extern u8 gSelectCameraData[];

/**
 * Draws one select-screen entry's model: sets up the actor's rotation matrix and
 * the select-screen view matrix, then walks the entry's part array (stride 0xAC)
 * and draws each part whose be_flg bit 0 is set, using the part's matrix at +0x48.
 */
void drawSelectEntryModel(void *arg0, void *arg1) {
    void *var_s0;
    u8 *temp_a1;
    u8 var_s2;
    u8 temp_v0;
    s32 _pad[12];

    (void)_pad;
    var_s0 = arg1;
    RotMatrix(arg0 + 0x74, arg0 + 0x24);
    temp_a1 = gSelectCameraData + 0x18;
    buildLookAtMatrix(temp_a1 + 4, temp_a1 + 0x14);
    setGeomOffset(0xA0, 0x78);
    setGeomScreen(0x12C);
    var_s2 = *(u8 *)(arg0 + 0x107);
    loop_0: {
        s32 temp_a2 = *(s32 *)var_s0;
        if (temp_a2 & 1) {
            updatePartsTransform(arg0, var_s0, temp_a2, var_s0 + 0x48);
        }
        var_s0 += 0xAC;
    } if ((--var_s2 & 0xFF) != 0) { goto loop_0; }
}
