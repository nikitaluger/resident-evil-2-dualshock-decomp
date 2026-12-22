/* identical to func_800773EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gRotDirWork[];
extern s32 sWorkMatrix[];
void RotMatrix(s16 *arg0, s32 *arg1);
void mulRotMatrix(s32 *arg0, s32 *arg1);
void ApplyMatrix(s32 *arg0, s32 *arg1, s32 *arg2);

/**
 * Builds a rotation matrix from dir, concatenates it with m, and applies the result to vec, storing
 * into out.
 */
void applyMatrixByDir(s16 dir, s32 *m, s32 *vec, s32 *out) {
    register s16 *angles;
    register s32 *mat;

    angles = &gRotDirWork[0];
    *angles = dir;
    mat = sWorkMatrix;
    RotMatrix(angles - 1, mat);
    mulRotMatrix(m, mat);
    ApplyMatrix(mat, vec, out);
}
