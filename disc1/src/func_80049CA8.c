s32 Check_event_flg(s32 arg0, u32 arg1);
void func_8008FAE4(void *arg0);
s32 func_8008FCE8(void *arg0, void *arg1);
void setGeomOffset(s32 arg0, s32 arg1);
void addPrimToList(s32 arg0, void *arg1);
void func_800912AC(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern u8 *pRoom[];
extern s16 gCutNo[];
extern u32 gCutSprtPrims[];
extern u8 *gCutSpriteState[];

void func_80049CA8(void) {
    s16 *base;
    u8 *p;
    u8 *var_s4;
    s32 n;
    s16 v;
    s32 temp_s6;
    s16 *temp_s5;
    u8 *var_s2;
    u32 *var_s7;
    u8 *temp_s0;
    u8 *temp_s1;

    setGeomOffset(0xA0, 0x78);
    base = gCutNo;
    p = pRoom[0];
    var_s4 = gCutSpriteState[0];
    n = *p;
    v = *base;
    var_s4 = var_s4 + (n * 4);
    { s32 __add_a = (v << 4); s32 __add_b = (s32)(base + 0x84); temp_s6 = __add_b + __add_a; }
    if (n != 0) {
        temp_s5 = (s16 *)((u8 *)base - 0x6240);
        var_s7 = gCutSprtPrims;
        var_s2 = var_s4;
        var_s2 += 2;
        n -= 1;
        do {
            var_s4 -= 4;
            var_s2 -= 4;
            if ((*var_s4 & 1) && (Check_event_flg(temp_s6, *(u8 *)(var_s2 - 1)) != 0)) {
                temp_s0 = (u8 *)var_s7[((u8 *)temp_s5)[0]] + (n << 5);
                temp_s1 = temp_s0 + 0xC;
                func_8008FAE4(temp_s1);
                func_800912AC(temp_s0, 1, 0, 0x95, 0);
                func_8008FCE8(temp_s0, temp_s1);
                addPrimToList(*(s32 *)((u8 *)temp_s5 - 0x3B4) + (*(u16 *)var_s2 * 4), temp_s0);
            }
            if (n == 0) {
                break;
            }
            n -= 1;
        } while (1);
    }
}
