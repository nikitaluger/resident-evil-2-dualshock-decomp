/* identical to func_80062618 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x14E - 7];
    u8 f14E;
    u8 pad14F[0x180 - 0x14F];
    s32 f180;
    s32 f184;
} Obj62618;

void func_80062650(void *arg0, s32 arg1, s32 arg2);
void updatePlayerFootMatrix(void *arg0, s32 arg1, s32 arg2);

void func_800625F0(Obj62618 *arg0) {
    func_80062650(arg0, arg0->f180, arg0->f184);
    if ((arg0->f6 != 0) || (arg0->f14E == 0)) {
        updatePlayerFootMatrix(arg0, 0, 1);
    }
}
