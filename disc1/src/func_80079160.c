extern volatile s32 *D_800AB230;

void func_80079160(void) {
    *D_800AB230 = (*D_800AB230 & 0xF0FFFFFF) | 0x22000000;
}
