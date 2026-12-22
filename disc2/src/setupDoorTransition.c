/* Door-transition work structures. */
typedef struct {
    u32 *pTim;          /* 0x00: TIM uploaded to VRAM */
    s32 *pTmd;          /* 0x04: door model TMD */
    s32 unk08;          /* 0x08 */
    s32 mode;           /* 0x0C */
    s32 screenW;        /* 0x10 */
    s32 screenH;        /* 0x14 */
    u8 pad18[0x22E - 0x18];
    s16 frame;          /* 0x22E: door animation frame */
    u8 pad230[0x248 - 0x230];
    s16 sndFlag;        /* 0x248: play a sound when the door closes */
} DoorGfx;

/* g_pDoorWork is an array of ten 0x14C-byte door slots; only its ends are
 * addressed as symbols here. */
typedef struct {
    s32 first;          /* 0x00: g_pDoorWork[0] */
    u8 pad4[0x20];
    s32 last;           /* 0x24: g_pDoorWork[9] */
} DoorWorkTable;

/* Base of the four script-engine slots used by the door script (10..13). */
typedef struct {
    u8 pad0[0x5D4];
    s32 *pScd;          /* 0x5D4: script data */
} SceWork;

extern DoorGfx *gDoor;
extern s32 g_doorBusy;
extern void *gDoorWorkPtr;
extern s32 gSysFlag[];
extern s16 gSpriteTexPage;
extern s16 D_800D47BC;
extern s16 D_800D47BE;
extern s16 D_800D47C0;
extern s16 D_800D47C2;
extern SceWork g_doorSce;
extern Rcut g_roomCameraCut;
extern DoorWorkTable g_pDoorWork;
void loadDoorTexture(void);
s32 loadTimImage(s32 arg0);
s32 setTmdTexture(s32 arg0, s32 *arg1, s32 arg2, s32 arg3);
void initSceneTaskEvent(u8 *pSce, u32 Evt_no);
void setGeomScreen(s32 arg0);
void buildLookAtMatrix(void *arg0, void *arg1);
void bgSetMode(s32 arg0, s32 arg1);

/**
 * Door-transition setup. Saves the room camera cut, starts the door data read,
 * points the ten door work slots at the buffer below 0x801BDDF8 and clears
 * them, uploads the door TIM and patches the door TMD texture page, starts the
 * door script task, and rebuilds the view matrix from the saved camera.
 */
void setupDoorTransition(void) {
    Rcut rcut;
    s32 val;
    s32 ptr;
    s32 cnt;
    s32 ofs;
    u16 *dst;
    void *p;

    rcut = g_roomCameraCut;
    g_doorBusy = 1;
    loadDoorTexture();
    gDoor = (DoorGfx *)0x801BD000;
    cnt = 9;
    ofs = (s32)&g_pDoorWork.last;
    ptr = 0x801BDDF8;
    gSysFlag[0] |= 0x02000000;
    do {
        *(s32 *)ofs = ptr;
        ofs -= 4;
        cnt -= 1;
        ptr -= 0x14C;
    } while (cnt >= 0);
    dst = (u16 *)g_pDoorWork.first;
    if ((u32)(g_pDoorWork.last + 0x146) >= (u32)dst) {
        do {
            *dst = 0;
            dst += 1;
        } while ((u32)(g_pDoorWork.last + 0x146) >= (u32)dst);
    }
    gSpriteTexPage = 0x1F15;
    val = *(s32 *)0x801A1004;
    val += 0x801A1000;
    *(s32 *)0x801A1004 = val;
    *(s32 *)0x801A1000 += 0x801A1000;
    gDoor->pTim = (u32 *)val;
    loadTimImage(val);
    p = gDoor;
    ptr = *(s32 *)0x801A1000;
    ((DoorGfx *)p)->pTmd = (s32 *)ptr;
    p = gDoorWorkPtr;
    if (((u8 *)p)[0xC] != 0x28) {
        val = 1;
        cnt = 0x15;
        ofs = 0x1F;
    } else {
        val = 1;
        cnt = 0;
        ofs = 0;
    }
    setTmdTexture(val, (s32 *)ptr, cnt, ofs);
    cnt = 0xA;
    ofs = -1;
    ptr = (s32)&g_doorSce;
    g_doorBusy = 0;
    gDoor->mode = 3;
    gDoor->screenW = 0x140;
    gDoor->screenH = 0xF0;
    gDoor->frame = 0;
    gDoor->pTmd = (s32 *)((s32)gDoor->pTmd + 0xC);
    do {
        ((u8 *)ptr)[3] = (u8)cnt;
        ((u8 *)ptr)[1] = 0;
        ((u8 *)ptr)[2] = 0;
        ((u8 *)ptr)[4] = (u8)ofs;
        ((u8 *)ptr)[8] = (u8)ofs;
        ptr += 0x174;
    } while (++cnt < 0xE);
    g_doorSce.pScd = (s32 *)0x801A1008;
    initSceneTaskEvent((u8 *)&g_doorSce, 0);
    setGeomScreen(0x122);
    buildLookAtMatrix(&rcut.View_p, &rcut.View_r);
    bgSetMode(2, 0);
    val = (s32)gDoorWorkPtr;
    D_800D47BC = ((u8 *)val)[0xD] & 0xFF7F;
    D_800D47BE = 1;
    dst = (u16 *)gDoor;
    D_800D47C0 = ((u8 *)val)[0xD] & 0x80;
    D_800D47C2 = ((u8 *)val)[0xC];
    *(s16 *)((u8 *)dst + 0x248) = 0;
}
