extern s32 D_8009DB40[];
extern s32 D_800CE2F0;
void *func_8008E1AC(void *arg0, void *arg1);
void func_8002CEB0(void *arg0, void *arg1, void *arg2);
void *func_8008DBBC(void *arg0, void *arg1);
void func_80076F40(void *arg0);
void func_8008DD4C(void *arg0);
u32 func_8002C83C(void *arg0, void *arg1);
void func_80027434(void *arg0, void *arg1, s32 arg2, void *arg3);
void transformEnemyPartMatrix(void *arg0, void *arg1, s32 arg2, void *arg3);

typedef struct {
    s16 mat[9];
    s32 trans[3];
} FrameMat;

/**
 * Builds an entity's part-transform matrix and applies it to each model part. Computes rotation (and
 * optional world composition/scale) from entity state, sets color matrix, then dispatches per-part
 * matrix transforms based on hit-test and part flags.
 */
void func_80027160(void *arg0, void *arg1, u32 arg2, void *arg3) {
    s32 scale[3];
    FrameMat frameMat;
    u8 *partData;
    u8 partCount;

    if (arg2 & 0x2000000) {
        func_8008E1AC((u8 *) arg0 + 0x74, frameMat.mat);
        if (arg2 & 0x1000000) {
            frameMat.trans[0] = *(s32 *) ((u8 *) arg0 + 0x38);
            frameMat.trans[1] = *(s32 *) ((u8 *) arg0 + 0x3C);
            frameMat.trans[2] = *(s32 *) ((u8 *) arg0 + 0x40);
            func_8002CEB0(*(void **) ((u8 *) arg0 + 0x80), frameMat.mat, (u8 *) arg0 + 0x24);
        } else {
            gte_SetRotMatrix(*(void **) ((u8 *) arg0 + 0x80));
            gte_ldsvc(frameMat.mat);
            gte_rtir();
            gte_stsvc((u8 *) arg0 + 0x24);
            gte_ldsvc(frameMat.mat + 1);
            gte_rtir();
            gte_stsvc((u8 *) arg0 + 0x26);
            gte_ldsvc(frameMat.mat + 2);
            gte_rtir();
            gte_stsvc((u8 *) arg0 + 0x28);
        }
    } else {
        func_8008E1AC((u8 *) arg0 + 0x74, (u8 *) arg0 + 0x24);
    }
    if (arg2 & 0x800) {
        scale[0] = *(s16 *) ((u8 *) arg0 + 0x176);
        scale[1] = *(s16 *) ((u8 *) arg0 + 0x176);
        scale[2] = *(s16 *) ((u8 *) arg0 + 0x176);
        func_8008DBBC((u8 *) arg0 + 0x24, scale);
    }
    func_80076F40((u8 *) arg1 + 0x5C);
    func_8008DD4C(D_8009DB40);
    partCount = *(u8 *) ((u8 *) arg0 + 0x107);
    if (func_8002C83C(arg3, *(void **) &D_800CE2F0) != 0 && (arg2 & 0x80000) == 0) {
        do {
            if (*(s32 *) arg1 & 1) {
                func_80027434(arg0, arg1, *(s32 *) arg1, (u8 *) arg1 + 0x48);
            }
            arg1 += 0xAC;
        } while (--partCount != 0);
    } else {
        partData = (u8 *) arg1 + 0x48;
        do {
            if (*(s32 *) arg1 & 0x9000) {
                if (*(s32 *) arg1 & 1) {
                    func_80027434(arg0, arg1, *(s32 *) arg1, partData);
                }
            } else if (*(s32 *) arg1 & 1) {
                transformEnemyPartMatrix(arg0, arg1, *(s32 *) arg1, partData);
            }
            partData += 0xAC;
            arg1 += 0xAC;
        } while (--partCount != 0);
    }
}
