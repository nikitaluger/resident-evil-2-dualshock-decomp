void updateMessageText(s32 *arg0);
void func_800316A8(s32 *arg0);
void func_80031AC4(void);
extern s32 D_800E2AB0;
extern u8 D_800E873C;

void func_8003022C(void) {
    s32 *p;

    p = &D_800E2AB0;
    if (D_800E873C & 0x80) {
        updateMessageText(p);
    }
    func_800316A8(p);
    func_80031AC4();
}
