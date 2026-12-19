typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Rec800CFC30;

extern Rec800CFC30 Player_Pos_x;

s32 getTurnDirection(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void turnTowardPoint(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 m0;
    s32 m4;
} Rec_arg0;

void func_80062490(Rec_arg0 *arg0) {
    if (getTurnDirection(arg0, Player_Pos_x.m0, Player_Pos_x.m8, 0x50) == 0) {
        arg0->m4 = 1;
        return;
    }
    turnTowardPoint(arg0, Player_Pos_x.m0, Player_Pos_x.m8, 0x50);
}
