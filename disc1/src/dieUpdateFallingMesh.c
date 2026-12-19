extern s32 dieDemo;
extern u8 gCbufId[];
extern s32 D_800CC228[];
void addPrimToList(s32 *ot, s32 *prim);
#define AddPrim addPrimToList

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} DIE_MESH_VERT;

typedef struct {
    u32 tag;
    u8 c0;
    u8 pad05[3];
    u32 xy0;
    u32 pad0C;
    u8 c1;
    u8 pad15[3];
    u32 xy1;
    u32 pad18;
    u8 c2;
    u8 pad1D[3];
    u32 xy2;
    u32 pad24;
    u8 c3;
    u8 pad29[3];
    u32 xy3;
    u8 pad30[4];
} DIE_MESH_POLY;

typedef struct {
    u16 state;
    u16 timer;
    u8 fallSpeed;
    u8 speedTimer;
    u8 pad06[2];
    u8 primBuf[2][0x3400];
    union {
        DIE_MESH_VERT verts[128][17];
        struct {
            u8 pad0[0x908];
            s16 shade[128][17];
        } shadeData;
    } mesh;
    u8 padAfter[0xEB54 - 0x6808 - 128 * 17 * 8];
    s16 targetTime;
} DIE_MESH_WORK;

#define pDiedemoWork (*(DIE_MESH_WORK **)((u8 *)&dieDemo + 0x208))

/**
 * Animates and renders the death-demo falling mesh effect.
 * Waits until the timer reaches targetTime, then scrolls the 17x17 vertex grid
 * downward, fades quad colors from the shade table, and submits GTE-transformed
 * quads to the ordering table each frame.
 */
void dieUpdateFallingMesh(void) {
    s16 col;
    s16 row;
    u16 nextState;
    u8 nextSpeed;
    u8 nextSpeedTimer;
    u8 cbuf;
    DIE_MESH_POLY *poly;
    DIE_MESH_POLY *polyAlt;
    s16 zOffset;
    s16 shadeVal;
    s16 shadeTmp;
    DIE_MESH_VERT quad[4];
    DIE_MESH_WORK *work;

    nextState = pDiedemoWork->timer + 1;
    pDiedemoWork->timer = nextState;
    if ((s16)nextState < pDiedemoWork->targetTime) {
        return;
    }
    for (col = 0; col < 17; col++) {
        for (row = 0; row < 17; row++) {
            if (pDiedemoWork->fallSpeed != 0) {
                pDiedemoWork->mesh.verts[row][col].y += pDiedemoWork->fallSpeed;
            }
        }
    }
    nextSpeedTimer = pDiedemoWork->speedTimer;
    nextSpeedTimer--;
    pDiedemoWork->speedTimer = nextSpeedTimer;
    if (nextSpeedTimer == 0) {
        switch (pDiedemoWork->fallSpeed) {
            case 4:
                pDiedemoWork->speedTimer = 3;
                break;
            case 3:
                pDiedemoWork->speedTimer = 5;
                break;
            case 2:
                pDiedemoWork->speedTimer = 8;
                break;
            default:
                pDiedemoWork->speedTimer = 1;
                break;
        }
        work = pDiedemoWork;
        nextSpeed = work->fallSpeed;
        if (nextSpeed == 0) {
            nextSpeed = 0;
        } else {
            nextSpeed--;
        }
        work->fallSpeed = nextSpeed;
    }
    cbuf = gCbufId[0];
    poly = (DIE_MESH_POLY *)pDiedemoWork->primBuf[cbuf];
    polyAlt = (DIE_MESH_POLY *)pDiedemoWork->primBuf[cbuf ^ 1];
    for (col = 0; col < 16; col++) {
        for (row = 0; row < 16; row++) {
            quad[0] = *(DIE_MESH_VERT *)((u8 *)pDiedemoWork + 0x6808 + row * 136 + col * 8);
            quad[1] = *(DIE_MESH_VERT *)((u8 *)pDiedemoWork + 0x6808 + row * 136 + col * 8 + 136);
            quad[2] = *(DIE_MESH_VERT *)((u8 *)pDiedemoWork + row * 136 + (col << 3) + 0x6810);
            quad[3] = *(DIE_MESH_VERT *)((u8 *)pDiedemoWork + row * 136 + (col << 3) + 0x6898);
            gte_ldv3(&quad[0], &quad[1], &quad[2]);
            gte_rtpt();
            zOffset = pDiedemoWork->timer - (u16)pDiedemoWork->targetTime;
            gte_stsxy3((u8 *)poly + 8, (u8 *)poly + 0x14, (u8 *)poly + 0x20);
            gte_ldv0(&quad[3]);
            gte_rtps();
            gte_stsxy2((u8 *)poly + 0x2C);
            quad[0].z += zOffset * col >> 1;
            quad[1].z += zOffset * col >> 1;
            quad[2].z += zOffset * (col + 1) >> 1;
            quad[3].z += zOffset * (col + 1) >> 1;
            shadeTmp = pDiedemoWork->mesh.shadeData.shade[row][col];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += poly->c0;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            poly->c0 = shadeVal;
            polyAlt->c0 = shadeVal;
            shadeTmp = pDiedemoWork->mesh.shadeData.shade[row + 1][col];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += poly->c1;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            poly->c1 = shadeVal;
            polyAlt->c1 = shadeVal;
            shadeTmp = pDiedemoWork->mesh.shadeData.shade[row][col + 1];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += poly->c2;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            poly->c2 = shadeVal;
            polyAlt->c2 = shadeVal;
            shadeTmp = pDiedemoWork->mesh.shadeData.shade[row + 1][col + 1];
            shadeVal = (0xFF - shadeTmp) / 28;
            shadeVal += poly->c3;
            if (shadeVal >= 0xFB) {
                shadeVal = 0xFA;
            }
            poly->c3 = shadeVal;
            polyAlt->c3 = shadeVal;
            AddPrim((s32 *)((u8 *)D_800CC228[0] + 0x14), (s32 *)poly);
            poly++;
            polyAlt++;
        }
    }
    if (pDiedemoWork->targetTime + 0x30 < (s16)pDiedemoWork->timer) {
        nextState = pDiedemoWork->state;
        pDiedemoWork->timer = 0;
        pDiedemoWork->state = nextState + 1;
    }
}
