s32 checkBitFlag(s32 arg0, u32 arg1);
void func_8008FA9C(void *arg0);
s32 func_8008FCA0(void *arg0, void *arg1);
void setGeomOffset(s32 arg0, s32 arg1);
void addPrimitive(s32 arg0, void *arg1);
void setDrawMode(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern u8 *gRoomWork[];
extern s16 gViewIndex[];
extern u32 g_roomSprt[];
extern u8 *g_pSpriteWork[];

/**
 * Builds the sprite primitives for the current room view.  Walks the view's
 * sprite entries backwards, and for each visible entry whose bit is set in the
 * view mask it fills a 0x20-byte primitive, sets its draw mode and links it into
 * the ordering table.
 */
void buildCutSceneSprites(void) {
    s16 *viewBase;
    u8 *roomWork;
    u8 *spriteEntry;
    s32 spriteIdx;
    s16 viewNo;
    s32 viewMask;
    s16 *roomState;
    u8 *spriteParam;
    u32 *sprtTable;
    u8 *prim;
    u8 *primEnv;

    setGeomOffset(0xA0, 0x78);
    viewBase = gViewIndex;
    roomWork = gRoomWork[0];
    spriteEntry = g_pSpriteWork[0];
    spriteIdx = *roomWork;
    viewNo = *viewBase;
    spriteEntry = spriteEntry + (spriteIdx * 4);
    { s32 __add_a = (viewNo << 4); s32 __add_b = (s32)(viewBase + 0x84); viewMask = __add_b + __add_a; }
    if (spriteIdx != 0) {
        roomState = (s16 *)((u8 *)viewBase - 0x6240);
        sprtTable = g_roomSprt;
        spriteParam = spriteEntry;
        spriteParam += 2;
        spriteIdx -= 1;
        do {
            spriteEntry -= 4;
            spriteParam -= 4;
            if ((*spriteEntry & 1) && (checkBitFlag(viewMask, *(u8 *)(spriteParam - 1)) != 0)) {
                prim = (u8 *)sprtTable[((u8 *)roomState)[0]] + (spriteIdx << 5);
                primEnv = prim + 0xC;
                func_8008FA9C(primEnv);
                setDrawMode(prim, 1, 0, 0x95, 0);
                func_8008FCA0(prim, primEnv);
                addPrimitive(*(s32 *)((u8 *)roomState - 0x3B4) + (*(u16 *)spriteParam * 4), prim);
            }
            if (spriteIdx == 0) {
                break;
            }
            spriteIdx -= 1;
        } while (1);
    }
}
