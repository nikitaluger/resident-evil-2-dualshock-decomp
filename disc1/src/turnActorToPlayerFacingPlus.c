s32 angleRemaining(void *, s32, s32);
void turnAngleToward(void *, s32, s32);
extern s16 gPlayerFacingY[];

/* Turns an actor toward Player_Cdir_y[0] + 0x800: if already within the small step, sets a completion flag at offset 4; otherwise turns by the larger step. */ void turnActorToPlayerFacingPlus(void *actor) {
    if (angleRemaining(actor, gPlayerFacingY[0] + 0x800, 0x50) == 0) {
        *(s32 *)((s8 *)actor + 4) = 1;
        return;
    }
    turnAngleToward(actor, gPlayerFacingY[0] + 0x800, 0xA0);
}
