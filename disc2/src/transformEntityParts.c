extern s32 g_colorMatrix[];
extern s32 pVcutArea;
void *RotMatrix(void *arg0, void *arg1);
void ComposeMatrix(void *arg0, void *arg1, void *arg2);
void *scaleMatrix(void *arg0, void *arg1);
void setUpLighting(void *arg0);
void setColorMatrix(void *arg0);
u32 CheckPointInVcutArea(void *arg0, void *arg1);
void updatePartsTransform(void *arg0, void *arg1, s32 arg2, void *arg3);
void transformAndDrawEnemyPart(void *arg0, void *arg1, s32 arg2, void *arg3);

typedef struct {
    s16 mat[9];
    s32 trans[3];
} FrameMat;

/**
 * Builds an entity's part-transform matrix and applies it to each model part. Computes rotation (and
 * optional world composition/scale) from entity state, sets color matrix, then dispatches per-part
 * matrix transforms based on hit-test and part flags.
 */
void transformEntityParts(void *entity, void *parts, u32 flags, void *point) {
    s32 scale[3];
    FrameMat frameMat;
    u8 *partPtr;
    u8 count;

    if (flags & 0x2000000) {
        RotMatrix((u8 *) entity + 0x74, frameMat.mat);
        if (flags & 0x1000000) {
            frameMat.trans[0] = *(s32 *) ((u8 *) entity + 0x38);
            frameMat.trans[1] = *(s32 *) ((u8 *) entity + 0x3C);
            frameMat.trans[2] = *(s32 *) ((u8 *) entity + 0x40);
            ComposeMatrix(*(void **) ((u8 *) entity + 0x80), frameMat.mat, (u8 *) entity + 0x24);
        } else {
            gte_SetRotMatrix(*(void **) ((u8 *) entity + 0x80));
            gte_ldsvc(frameMat.mat);
            gte_rtir();
            gte_stsvc((u8 *) entity + 0x24);
            gte_ldsvc(frameMat.mat + 1);
            gte_rtir();
            gte_stsvc((u8 *) entity + 0x26);
            gte_ldsvc(frameMat.mat + 2);
            gte_rtir();
            gte_stsvc((u8 *) entity + 0x28);
        }
    } else {
        RotMatrix((u8 *) entity + 0x74, (u8 *) entity + 0x24);
    }
    if (flags & 0x800) {
        scale[0] = *(s16 *) ((u8 *) entity + 0x176);
        scale[1] = *(s16 *) ((u8 *) entity + 0x176);
        scale[2] = *(s16 *) ((u8 *) entity + 0x176);
        scaleMatrix((u8 *) entity + 0x24, scale);
    }
    setUpLighting((u8 *) parts + 0x5C);
    setColorMatrix(g_colorMatrix);
    count = *(u8 *) ((u8 *) entity + 0x107);
    if (CheckPointInVcutArea(point, *(void **) &pVcutArea) != 0 && (flags & 0x80000) == 0) {
        do {
            if (*(s32 *) parts & 1) {
                updatePartsTransform(entity, parts, *(s32 *) parts, (u8 *) parts + 0x48);
            }
            parts += 0xAC;
        } while (--count != 0);
    } else {
        partPtr = (u8 *) parts + 0x48;
        do {
            if (*(s32 *) parts & 0x9000) {
                if (*(s32 *) parts & 1) {
                    updatePartsTransform(entity, parts, *(s32 *) parts, partPtr);
                }
            } else if (*(s32 *) parts & 1) {
                transformAndDrawEnemyPart(entity, parts, *(s32 *) parts, partPtr);
            }
            partPtr += 0xAC;
            parts += 0xAC;
        } while (--count != 0);
    }
}
