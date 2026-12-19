typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad1[0x154 - 8];
    u16 f154;
    u8 pad2[0x1B4 - 0x156];
    void *f1B4;
    u8 pad3[0x22A - 0x1B8];
    u8 f22A;
} SA;

typedef struct {
    u32 f0;
    u8 pad1[0x10E - 4];
    u16 f10E;
    u8 pad2[0x156 - 0x110];
    s16 f156;
} SB;

extern SB *pNearEnemy0;
void *func_80065A0C(SA *, SB *);
void *func_80065B18(SA *, SB *);

void func_80060CFC(SA *arg0, s32 arg1) {
    SB *p;

    p = pNearEnemy0;
    if (arg0->f22A == 0) {
        if ((arg1 & 0xF) == 0xA) {
            p = func_80065A0C(arg0, p);
            if (p == NULL) {
                return;
            }
            if (p->f156 < 0 || (p->f10E & 0x2000)) {
                p = func_80065B18(arg0, p);
            }
        }
        if (p != NULL && p->f156 >= 0) {
            if (!(p->f10E & 0x2000)) {
                arg0->f4 = 0x501;
                arg0->f1B4 = p;
                arg0->f154 = (arg0->f154 & 0x1FFF) | 0x4000;
            } else if ((p->f10E & 1) && (p->f0 & 0x04000000)) {
                arg0->f4 = 0x501;
                arg0->f1B4 = p;
                arg0->f154 = (arg0->f154 & 0x1FFF) | 0x2000;
            }
        }
    }
}
