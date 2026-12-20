extern u8 gDsResultRing[];
extern u8 D_800C3E88[];
extern s32 gDsResultRingHead[];
void cdResultCopy(u8 *arg0, s32 arg1);

void dsCQPush(s32 arg0, s32 arg1, s32 arg2) {
    s32 *idx_ptr;
    u8 *base;

    idx_ptr = gDsResultRingHead;
    *(s32 *)(gDsResultRing + *idx_ptr * 0x10) = arg0;
    *(s8 *)(D_800C3E88 + *idx_ptr * 0x10) = arg1;
    base = (u8 *)idx_ptr - 0x7B;
    cdResultCopy(base + *idx_ptr * 0x10, arg2);
    *idx_ptr += 1;
    if (*idx_ptr >= 8) {
        *idx_ptr = 0;
    }
}
