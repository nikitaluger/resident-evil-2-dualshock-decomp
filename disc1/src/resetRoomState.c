extern s16 gSceWorkVars;   /* SCE VM work variable 0 */
extern s16 gSceWorkVar1;     /* SCE VM work variable 1 */
extern s16 D_800D47F0;     /* SCE VM work variable 2 */
extern s16 D_800D47F2;     /* SCE VM work variable 3 */
extern s32 D_800D4878;     /* room work word */
extern s32 D_800CFBE0;     /* status-flag words (gGameStatusFlags[2..5]); */
extern s32 D_800CFBE4;     /* [2] doubles as the item event-flag base */
extern s32 D_800CFBE8;
extern s32 D_800CFBEC;
extern s8 D_800D8CCE;      /* gScePart.Mizu_div_ctr (water subdivision counter) */

/**
 * Clears the per-room runtime state when the room scripts are (re)scheduled and
 * after they finish: the first four SCE VM work variables become -1, a room work
 * word and four status-flag words are zeroed, and the water-subdivision counter
 * is reset.
 */
void resetRoomState(void) {
    gSceWorkVars = -1;
    gSceWorkVar1 = -1;
    D_800D47F0 = -1;
    D_800D47F2 = -1;
    D_800D4878 = 0;
    D_800CFBE0 = 0;
    D_800CFBE4 = 0;
    D_800CFBE8 = 0;
    D_800CFBEC = 0;
    D_800D8CCE = 0;
}
