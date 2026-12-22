extern s16 gSceWorkVars;   /* SCE VM work variable 0 */
extern s16 gSceWorkVar1;     /* SCE VM work variable 1 */
extern s16 gSceWorkVar2;     /* SCE VM work variable 2 */
extern s16 gSceWorkVar3;     /* SCE VM work variable 3 */
extern s32 gRoomResetWork;     /* room work word */
extern s32 gCommonFlg;     /* status-flag words (gGameStatusFlags[2..5]); */
extern s32 gCommonFlg1;     /* [2] doubles as the item event-flag base */
extern s32 gCommonFlg2;
extern s32 gCommonFlg3;
extern s8 gMizuDivCtr;      /* gScePart.Mizu_div_ctr (water subdivision counter) */

/**
 * Clears the per-room runtime state when the room scripts are (re)scheduled and
 * after they finish: the first four SCE VM work variables become -1, a room work
 * word and four status-flag words are zeroed, and the water-subdivision counter
 * is reset.
 */
void resetRoomState(void) {
    gSceWorkVars = -1;
    gSceWorkVar1 = -1;
    gSceWorkVar2 = -1;
    gSceWorkVar3 = -1;
    gRoomResetWork = 0;
    gCommonFlg = 0;
    gCommonFlg1 = 0;
    gCommonFlg2 = 0;
    gCommonFlg3 = 0;
    gMizuDivCtr = 0;
}
