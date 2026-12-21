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

M2C_UNK updateDieDemoCamera();
M2C_UNK openDieDemoVab(M2C_UNK);
extern u8 gCdWork;

/* One camera cut of the death demo. Only its length is used here. */
typedef struct {
    u8 pad0[0x14];
    u16 duration;          /* 0x14: cut length in frames */
} DieDemoCut;

/* Death-demo work area (ovl_diedemo), camera phase. The fade phase shares it. */
typedef struct {
    char pad0[0x1B4];
    s16 eyeVelY;           /* 0x1B4: camera eye Y velocity */
    u16 cutNo;             /* 0x1B6: current death-demo cut number */
    u16 frameCtr;          /* 0x1B8: frames spent in the current cut */
    char pad1BA[0x28];
    s16 angStep;           /* 0x1E2: camera orbit angle step */
    s32 distDec;           /* 0x1E4: camera orbit distance decrement */
    char pad1E8[0x1];
    u8 sndTransFlg;        /* 0x1E9: set once the death-demo sound bank is loaded */
    char pad1EA[0x6];
    DieDemoCut *cut;       /* 0x1F0: current camera cut */
} DieDemoCutWork;
extern DieDemoCutWork dieDemo;

/**
 * Per-frame death-demo camera step: opens the death-demo sound bank on first
 * use, updates the camera, and advances to the next cut once the current cut
 * has run for its full duration.
 */
void updateDieDemoCameraCut(void) {
    u16 frame;

    if ((gCdWork == 0) && (dieDemo.sndTransFlg == 0)) {
        openDieDemoVab(0xC68);
        dieDemo.sndTransFlg = 1U;
    }
    updateDieDemoCamera();
    frame = dieDemo.frameCtr + 1;
    dieDemo.frameCtr = frame;
    if ((s32)M2C_FIELD(dieDemo.cut, u16 *, 0x14) < (s16)frame) {
        dieDemo.distDec = 0;
        dieDemo.angStep = 0;
        dieDemo.eyeVelY = 0;
        dieDemo.frameCtr = 0U;
        dieDemo.cutNo = (u16)(dieDemo.cutNo + 1);
    }
}
