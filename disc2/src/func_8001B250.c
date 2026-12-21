/* identical to func_8001B250 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 gActorCount[];

typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_8001B250_arg0;

void func_8001B250(void *arg0) {
    (((Rec_func_8001B250_arg0 *) arg0)->m0) = 0;
    (((Rec_func_8001B250_arg0 *) arg0)->m4) = 0;
    gActorCount[0] -= 1;
}
