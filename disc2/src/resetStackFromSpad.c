extern u32 gSystemFlg;
extern u32 D_800C3C28;

void resetStackFromSpad(void) {
    spad_reset_stack_body();
}
