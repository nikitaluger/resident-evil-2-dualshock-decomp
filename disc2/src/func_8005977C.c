/* identical to func_800597A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80079450(s32 arg0, s32 arg1);
s32 func_8007964C(s32 arg0);
void func_80079714(s32 *arg0);
extern char D_800D4ED0[];

void func_8005977C(void) {
    s32 i;
    s32 Ofs;
    u32 voice_bit;
    s32 Voice_info[16];

    i = 24;
    do {
        i--;
        voice_bit = 1 << i;
        if (func_8007964C(voice_bit) != 0) {
            Voice_info[0] = voice_bit;
            func_80079714(Voice_info);
            if ((u32)(Voice_info[7] + 0xFFFEBBBF) <= 0x2980E) {
                func_80079450(0, voice_bit);
            }
        }
    } while (i != 0);
    i = 24;
    do {
        i--;
        Ofs = i * 0x20;
        if ((*(s16 *)(D_800D4ED0 + Ofs + 4) != 4) || (*(u8 *)(D_800D4ED0 + Ofs + 1) != 3)) {
            *(u8 *)(D_800D4ED0 + Ofs) = 0;
            *(s16 *)(D_800D4ED0 + Ofs + 0x12) = 0;
        }
    } while (i != 0);
}
