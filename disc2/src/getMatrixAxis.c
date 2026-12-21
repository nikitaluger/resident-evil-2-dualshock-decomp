/* identical to func_800504DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern struct SVECTOR gSvecPosY;
void applyMatrixByDir(s32 arg0, s32 arg1, struct SVECTOR *arg2, struct SVECTOR *arg3);

/**
 * Classifies which signed world axis a matrix's local +Y axis points to by rotating reference vector
 * (0,32767,0); returns 0..5 for -Y,+X,-X,+Z,-Z.
 */
u32 getMatrixAxis(s32 *matrix) {
    struct SVECTOR vec;
    u32 axis;

    vec = gSvecPosY;
    applyMatrixByDir(0, (s32)matrix, &vec, &vec);
    axis = (vec.vy < -0x4000) ? 1 : 0;
    if (vec.vx > 0x4000) {
        axis = 2;
    }
    if (vec.vx < -0x4000) {
        axis = 3;
    }
    if (vec.vz > 0x4000) {
        axis = 4;
    }
    if (vec.vz < -0x4000) {
        axis = 5;
    }
    return axis;
}
