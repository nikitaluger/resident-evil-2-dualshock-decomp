s32 isEventFlagSet(s32 arg0, u32 arg1);
void initSprtTexPrim(void *arg0);
s32 concatPrim(void *arg0, void *arg1);
void setGeomOffset(s32 arg0, s32 arg1);
void addPrimToList(s32 arg0, void *arg1);
void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern u8 *gCurrentRoom[];
extern s16 gCutNo[];
extern u32 gCutSprtPrims[];
extern u8 *gCutSpriteState[];

/**
 * Builds the cutscene sprite primitives for the current cut: it walks the cut's sprite state entries,
 * checks each sprite's event flag, and for active sprites initialises a draw-mode plus SPRT primitive
 * pair and links them into the ordering list.
 */
void buildCutSceneSprites(void) {
    s16 *cutNoPtr;
    u8 *roomData;
    u8 *spriteState;
    s32 spriteNo;
    s16 cutNo;
    s32 eventParam;
    s16 *cutEntry;
    u8 *statePtr;
    u32 *sprtPrims;
    u8 *prim;
    u8 *primSub;

    setGeomOffset(0xA0, 0x78);
    cutNoPtr = gCutNo;
    roomData = gCurrentRoom[0];
    spriteState = gCutSpriteState[0];
    spriteNo = *roomData;
    cutNo = *cutNoPtr;
    spriteState = spriteState + (spriteNo * 4);
    { s32 __add_a = (cutNo << 4); s32 __add_b = (s32)(cutNoPtr + 0x84); eventParam = __add_b + __add_a; }
    if (spriteNo != 0) {
        cutEntry = (s16 *)((u8 *)cutNoPtr - 0x6240);
        sprtPrims = gCutSprtPrims;
        statePtr = spriteState;
        statePtr += 2;
        spriteNo -= 1;
        do {
            spriteState -= 4;
            statePtr -= 4;
            if ((*spriteState & 1) && (isEventFlagSet(eventParam, *(u8 *)(statePtr - 1)) != 0)) {
                prim = (u8 *)sprtPrims[((u8 *)cutEntry)[0]] + (spriteNo << 5);
                primSub = prim + 0xC;
                initSprtTexPrim(primSub);
                initDrawModePrim(prim, 1, 0, 0x95, 0);
                concatPrim(prim, primSub);
                addPrimToList(*(s32 *)((u8 *)cutEntry - 0x3B4) + (*(u16 *)statePtr * 4), prim);
            }
            if (spriteNo == 0) {
                break;
            }
            spriteNo -= 1;
        } while (1);
    }
}
