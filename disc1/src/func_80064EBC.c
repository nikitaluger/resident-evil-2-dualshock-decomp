extern void *gNearEnemies;
extern u16 gNearEnemyDist;
void turnTowardPoint(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_80064EBC(u8 *arg0) {
    s16 temp_v0;
    s32 var_a3;
    s32 var_a1;
    s32 var_a2;
    u16 temp_v1;
    u16 temp_d;
    void *p;

    p = gNearEnemies;
    temp_d = gNearEnemyDist;
    if (arg0[6] == 0) {
        *(s16 *)(arg0 + 0x158) = 0x32;
    }
    temp_v0 = *(s16 *)(arg0 + 0x158);
    if (temp_v0 != 0) {
        *(s16 *)(arg0 + 0x158) = temp_v0 - 1;
    }
    temp_v1 = *(u16 *)(arg0 + 0x21E);
    if (temp_v1 < 0x64) {
        *(s32 *)(arg0 + 4) = 0xB01;
        return;
    }
    if ((*(s16 *)(arg0 + 0x158) < 0x1E) && (temp_v1 >= 0x3E9)) {
        *(s32 *)(arg0 + 4) = 0xD01;
        return;
    }
    if (*(s16 *)(arg0 + 0x158) == 0) {
        *(s32 *)(arg0 + 4) = 0xD01;
    }
    if ((temp_d < 0x5DC) && !(*(s32 *)(arg0 + 0x110) & 1)) {
        var_a3 = 0x30;
        var_a1 = *(s32 *)((u8 *)p + 0x38);
        var_a2 = *(s32 *)(arg0 + 0x40);
    
    turnTowardPoint(arg0, var_a1, var_a2, var_a3);} else {
        var_a1 = *(s16 *)(arg0 + 0x1C4);
        var_a2 = *(s16 *)(arg0 + 0x1C6);
        var_a3 = -0x30;
    
    turnTowardPoint(arg0, var_a1, var_a2, var_a3);}
}
