/* identical to func_8007A280 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8008606C(s32, s32);
void func_800860CC(s32);
void func_8009575C(void);
void func_8009576C(void);
extern s32 D_800AB9E8;
extern s32 D_800AB9F0;
extern u8 D_800AB9F4;
extern u8 D_800AB9F5;
extern u8 D_800AB9F6;

void func_8007A238(void) {
    if (D_800AB9E8 == 0) {
        D_800AB9F5 = 0;
        if (D_800AB9F6 != 0x7F) {
            func_8009575C();
            if (D_800AB9F4 != 0) {
                func_800860CC(0);
                D_800AB9F4 = 0;
            } else if (D_800AB9F6 == 0) {
                func_8008606C(0, D_800AB9F0);
                D_800AB9F0 = 0;
            } else {
                func_8008606C(6, 0);
            }
            func_8009576C();
            D_800AB9F6 = 0x7F;
        }
    }
}
