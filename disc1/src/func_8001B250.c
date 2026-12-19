/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u8 D_800CFBF3[];

typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_8001B250_arg0;

void func_8001B250(void *arg0) {
    (((Rec_func_8001B250_arg0 *) arg0)->m0) = 0;
    (((Rec_func_8001B250_arg0 *) arg0)->m4) = 0;
    D_800CFBF3[0] -= 1;
}
