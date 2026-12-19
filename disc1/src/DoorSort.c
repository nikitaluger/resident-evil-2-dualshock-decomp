typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

/* MODEL_WORK: per-model primitive packet cursor and its colour word. */
typedef struct {
    u8 pad00[8];
    u8 *pPacket;
    u8 pad0C[0x60];
    u32 Poly_rgb;
} MODEL_WORK;

/* DOOR_WORK: the fields DoorSort reads. */
typedef struct {
    u8 pad00[0x10E];
    u16 Type;
    u8 pad110[0x34];
    u16 Attribute2;
} DOOR_WORK;

/* TMD_MEM: vertex/normal arrays plus six indices per polygon (n0,v0,n1,v1,n2,v2). */
typedef struct {
    SVECTOR *ver_top;
    void *pad04;
    SVECTOR *nor_top;
    void *pad0C;
    s16 *prim_top;
    s32 n_poly;
} TMD_MEM;

/* DOOR: per-frame packet write pointer, sort counters and the three projected
   vertices kept around for DivideGT3. */
typedef struct {
    u8 pad00[8];
    s32 pPackettop;
    u8 Divp[4];
    u8 pad10[0x21C];
    u16 Ctr1;
    u16 Ctr2;
    SVECTOR V0;
    SVECTOR V1;
    SVECTOR V2;
} DOOR;

extern DOOR *pDoor;
extern u8 gCbufId[];
extern s32 *G_pOt1;
extern s32 *G_pOt2;

s32 DivideGT3(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, void *a6, void *a7, void *a8, s32 a9, void *a10, void *a11);

#define ATTR2_OT_SWITCH        0x400
#define ATTR2_OT_MASK          0xC0
#define ATTR2_OT_1             0xC0
#define ATTR2_OT_1_NEAR        0x80
#define ATTR2_OT_2             0x40
#define ATTR2_SUBDIV_ACTIVE    0x20
#define ATTR2_PERSPECTIVE_WARP 0x2000
#define ATTR2_COLOR_SHIFT      13
#define DOOR_OT_NEAR_ENTRY     511

/**
 * DoorSort: transforms, lights, projects and depth-sorts one door model's
 * polygons. Each primitive is back-face culled (NCLIP), lit (NCCT), stored as
 * screen coordinates and colours in a 0x50-byte packet, then linked into the
 * ordering table (or passed to DivideGT3 while subdivision is active); the
 * near-OT switch in Attribute2 is toggled when the door's counter matches.
 */
void DoorSort(MODEL_WORK *mw, DOOR_WORK *pDoorwork, TMD_MEM *pTmd) {
    SVECTOR *pVer;
    SVECTOR *pNor;
    s16 *pPrim;
    u32 polyCount;
    s32 *pOt;
    SVECTOR *pN0;
    SVECTOR *pV1;
    SVECTOR *pV2;
    SVECTOR *pV0;
    u32 otMask;
    u32 vz;
    u32 otWork;
    s32 nclip;
    u8 polyCode;
    u32 tagWord;
    u8 *pPoly;
    s16 *pWarpScale;
    u8 *pG;

    if (((pDoorwork->Attribute2 & ATTR2_OT_SWITCH) != 0) && (pDoor->Ctr2 == pDoorwork->Type)) {
        if ((pDoorwork->Attribute2 & ATTR2_OT_MASK) == ATTR2_OT_MASK) {
            pDoorwork->Attribute2 &= ~ATTR2_OT_1_NEAR;
        } else {
            pDoorwork->Attribute2 |= ATTR2_OT_1_NEAR;
        }
    }
    polyCode = pDoorwork->Attribute2 >> ATTR2_COLOR_SHIFT;
    pG = gCbufId;
    pPoly = mw->pPacket + pG[0] * 40;
    pVer = pTmd->ver_top;
    pNor = pTmd->nor_top;
    pPrim = pTmd->prim_top;
    polyCount = pTmd->n_poly;
    *(u8 *)((u8 *)&mw->Poly_rgb + 3) = (polyCode & 2) | 0x34;
    gte_ldrgb(&mw->Poly_rgb);
    otMask = 0xFFFFFF;
    tagWord = 0x9000000;
    pV0 = pVer + pPrim[1];
    pV1 = pVer + pPrim[3];
    pV2 = pVer + pPrim[5];
    if (polyCount != 0) {
        pWarpScale = (s16 *)(pG + 0x6214);
        do {
            if ((pDoorwork->Attribute2 & ATTR2_PERSPECTIVE_WARP) != 0) {
                vz = pV1->vz;
                vz *= *pWarpScale;
                vz = (u16)(vz >> 8);
                pV1->vz = vz;
                vz = pV2->vz;
                vz *= *pWarpScale;
                vz = (u16)(vz >> 8);
                pV2->vz = vz;
                vz = pV0->vz;
                vz *= *pWarpScale;
                vz = (u16)(vz >> 8);
                pV0->vz = vz;
            }
            gte_ldv3(pV0, pV1, pV2);
            gte_rtpt();
            polyCount--;
            if ((pDoorwork->Attribute2 & ATTR2_SUBDIV_ACTIVE) != 0) {
                pDoor->V0 = *pV0;
                pDoor->V1 = *pV1;
                pDoor->V2 = *pV2;
            }
            pN0 = pNor + pPrim[0];
            pV1 = pNor + pPrim[2];
            pV2 = pNor + pPrim[4];
            gte_nclip();
            pPrim += 6;
            pV0 = pVer + pPrim[1];
            gte_stopz(&nclip);
            if (nclip < 0) {
                pPoly += 0x50;
                pDoor->Ctr1++;
                pV1 = pVer + pPrim[3];
                pV2 = pVer + pPrim[5];
                continue;
            }
            gte_ldv3(pN0, pV1, pV2);
            gte_ncct();
            pV1 = pVer + pPrim[3];
            pV2 = pVer + pPrim[5];
            gte_stsxy3_gt3(pPoly);
            gte_strgb3_gt3(pPoly);
            gte_avsz3();
            gte_stotz(&otWork);
            if (otWork >> 6) {
                switch (pDoorwork->Attribute2 & ATTR2_OT_MASK) {
                case ATTR2_OT_1:
                    pOt = G_pOt1;
                    pOt += otWork >> 7;
                    break;
                case ATTR2_OT_1_NEAR:
                    pOt = G_pOt1;
                    pOt += DOOR_OT_NEAR_ENTRY + (otWork >> 7);
                    break;
                case ATTR2_OT_2:
                    pOt = G_pOt2;
                    pOt += otWork >> 12;
                    break;
                }
                if ((pDoorwork->Attribute2 & ATTR2_SUBDIV_ACTIVE) != 0) {
                    pDoor->pPackettop = DivideGT3(&pDoor->V0, &pDoor->V1, &pDoor->V2, (u32 *)(pPoly + 0xC), (u32 *)(pPoly + 0x18), (u32 *)(pPoly + 0x24), (u32 *)(pPoly + 4), (u32 *)(pPoly + 4), (u32 *)(pPoly + 4), pDoor->pPackettop, pOt, pDoor->Divp);
                } else {
                    otWork = *pOt;
                    *pOt = (u32)pPoly & otMask;
                    *(u32 *)pPoly = (otWork & otMask) | tagWord;
                }
            }
            pDoor->Ctr1++;
            pPoly += 0x50;
        } while (polyCount != 0);
    }
}
