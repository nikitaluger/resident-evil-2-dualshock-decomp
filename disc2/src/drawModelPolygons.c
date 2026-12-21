/* identical to drawModelPolygons in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[8];
    u8 *field_08;
    u8 pad0C[0x60];
    u32 color;
} S_arg0;

typedef struct {
    u8 pad00[0x10E];
    u16 field_10E;
    u8 pad110[0x34];
    u16 flags;
} S_arg1;

typedef struct {
    SVECTOR *vec1;
    void *pad04;
    SVECTOR *vec2;
    void *pad0C;
    s16 *idx;
    s32 count;
} S_arg2;

typedef struct {
    u8 pad00[8];
    s32 field_08;
    u8 pad0C[0x220];
    u16 field_22C;
    u16 field_22E;
    SVECTOR field_230;
    SVECTOR field_238;
    SVECTOR field_240;
} S_env;

extern S_env *gDoor;
extern u8 gDrawBufferId[];
extern s32 *g_titleOtBase;
extern s32 *D_800CE268;
s32 addPolygonPrimitive(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7, void *a8, s32 a9, void *a10, void *a11);

/**
 * Draws a list of model polygons: scales the vertices if requested, transforms and lights them with
 * the GTE, back-face/guard-band clips, writes the projected screen coordinates and colours into the
 * primitive buffer, and links each polygon into the right ordering-table bucket by depth. Frame
 * counters in the render environment are updated as it goes.
 */
void drawModelPolygons(S_arg0 *arg0, S_arg1 *arg1, S_arg2 *arg2) {
    SVECTOR *pVer_base;
    SVECTOR *pNor_base;
    s16 *pPrim_iter;
    u32 polyLeft;
    s32 *pOt_entry;
    SVECTOR *s0;
    SVECTOR *s1;
    SVECTOR *s2;
    SVECTOR *s3;
    u32 addrMask;
    u32 vzValue;
    u32 otIndex;
    s32 nclipZ;
    u8 polyCode;
    u32 tagWord;
    u8 *pPoly;
    s16 *scale;
    u8 *pG;

    if (((arg1->flags & 0x400) != 0) && (gDoor->field_22E == arg1->field_10E)) {
        if ((arg1->flags & 0xC0) == 0xC0) {
            arg1->flags &= ~0x80;
        } else {
            arg1->flags |= 0x80;
        }
    }
    polyCode = arg1->flags >> 13;
    pG = gDrawBufferId;
    pPoly = arg0->field_08 + pG[0] * 40;
    pVer_base = arg2->vec1;
    pNor_base = arg2->vec2;
    pPrim_iter = arg2->idx;
    polyLeft = arg2->count;
    *(u8 *)((u8 *)&arg0->color + 3) = (polyCode & 2) | 0x34;
    gte_ldrgb(&arg0->color);
    addrMask = 0xFFFFFF;
    tagWord = 0x9000000;
    s3 = pVer_base + pPrim_iter[1];
    s1 = pVer_base + pPrim_iter[3];
    s2 = pVer_base + pPrim_iter[5];
    if (polyLeft != 0) {
        scale = (s16 *)(pG + 0x6214);
        do {
            if ((arg1->flags & 0x2000) != 0) {
                vzValue = s1->vz;
                vzValue *= *scale;
                vzValue = (u16)(vzValue >> 8);
                s1->vz = vzValue;
                vzValue = s2->vz;
                vzValue *= *scale;
                vzValue = (u16)(vzValue >> 8);
                s2->vz = vzValue;
                vzValue = s3->vz;
                vzValue *= *scale;
                vzValue = (u16)(vzValue >> 8);
                s3->vz = vzValue;
            }
            gte_ldv3(s3, s1, s2);
            gte_rtpt();
            polyLeft--;
            if ((arg1->flags & 0x20) != 0) {
                gDoor->field_230 = *s3;
                gDoor->field_238 = *s1;
                gDoor->field_240 = *s2;
            }
            s0 = pNor_base + pPrim_iter[0];
            s1 = pNor_base + pPrim_iter[2];
            s2 = pNor_base + pPrim_iter[4];
            gte_nclip();
            pPrim_iter += 6;
            s3 = pVer_base + pPrim_iter[1];
            gte_stopz(&nclipZ);
            if (nclipZ < 0) {
                pPoly += 0x50;
                gDoor->field_22C++;
                s1 = pVer_base + pPrim_iter[3];
                s2 = pVer_base + pPrim_iter[5];
                continue;
            }
            gte_ldv3(s0, s1, s2);
            gte_ncct();
            s1 = pVer_base + pPrim_iter[3];
            s2 = pVer_base + pPrim_iter[5];
            gte_stsxy3_gt3(pPoly);
            gte_strgb3_gt3(pPoly);
            gte_avsz3();
            gte_stotz(&otIndex);
            if (otIndex >> 6) {
                switch (arg1->flags & 0xC0) {
                case 0xC0:
                    pOt_entry = g_titleOtBase;
                    pOt_entry += otIndex >> 7;
                    break;
                case 0x80:
                    pOt_entry = g_titleOtBase;
                    pOt_entry += 511 + (otIndex >> 7);
                    break;
                case 0x40:
                    pOt_entry = D_800CE268;
                    pOt_entry += otIndex >> 12;
                    break;
                }
                if ((arg1->flags & 0x20) != 0) {
                    gDoor->field_08 = addPolygonPrimitive(&gDoor->field_230, &gDoor->field_238, &gDoor->field_240, (u32 *)(pPoly + 0xC), (u32 *)(pPoly + 0x18), (u32 *)(pPoly + 0x24), (u32 *)(pPoly + 4), (u32 *)(pPoly + 4), (u32 *)(pPoly + 4), gDoor->field_08, pOt_entry, (u8 *)gDoor + 0xC);
                } else {
                    otIndex = *pOt_entry;
                    *pOt_entry = (u32)pPoly & addrMask;
                    *(u32 *)pPoly = (otIndex & addrMask) | tagWord;
                }
            }
            gDoor->field_22C++;
            pPoly += 0x50;
        } while (polyLeft != 0);
    }
}
