/* identical to func_80088D44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gMovieSlotStatus;

void func_80088CFC(s32 arg0, u32 arg1) {
    u8 __repair_frame[8];
    s32 temp_v0;
    u32 var_a2;

    var_a2 = 0;
    if (arg1 != 0) {
        do {
            temp_v0 = var_a2 + arg0;
            var_a2 += 1;
            *(s32 *)(gMovieSlotStatus + (temp_v0 << 5)) = 0;
        } while (var_a2 < arg1);
    }
}
