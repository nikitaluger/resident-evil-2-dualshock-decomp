/* identical to func_80062490 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Rec800CFC30;

extern Rec800CFC30 doorSoundPos;

s32 getTurnDirection(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void turnTowardPoint(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 m0;
    s32 m4;
} Rec_arg0;

void func_80062468(Rec_arg0 *arg0) {
    if (getTurnDirection(arg0, doorSoundPos.m0, doorSoundPos.m8, 0x50) == 0) {
        arg0->m4 = 1;
        return;
    }
    turnTowardPoint(arg0, doorSoundPos.m0, doorSoundPos.m8, 0x50);
}
