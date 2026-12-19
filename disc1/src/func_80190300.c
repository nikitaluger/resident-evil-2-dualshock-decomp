void func_8002C2B0();
void func_8002C324();
void titleMojiDisp();
extern u16 gKeyPressed;
extern u8 gTitleWork[];
extern u8 gTitleNextSubRoutine;
extern s16 D_80197010;
extern s16 gTitleKido;

void func_80190300(void) {
    u8 *p;

    p = gTitleWork;
    func_8002C2B0(3, gTitleKido << 7, 0, 0);
    if (gKeyPressed & 0x9FF) {
        D_80197010 = 0x20;
        gTitleNextSubRoutine = 1;
    }
    if (gTitleNextSubRoutine == 0) {
        gTitleKido = (u16)gTitleKido - 4;
    } else {
        gTitleKido = (u16)gTitleKido - 0x20;
    }
    if (*(s16 *)(p + 0x12) <= 0) {
        if (p[2] == 0) {
            *(s16 *)(p + 0x10) = 0x20;
        }
        *(s16 *)(p + 0x12) = 0;
        p[2] = 0;
        p[1] += 1;
        func_8002C324(3);
    }
    titleMojiDisp(0, p[2], 0, 0);
}
