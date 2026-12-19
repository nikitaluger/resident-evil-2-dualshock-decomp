/* identical to func_8007B5B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 w;
    u8 pad[2];
    u8 b;
    u8 c;
} S8;

void func_8007FB44(s16, s16, s16, S8 *);
void func_80081320(s16, s16, s16, S8 *);

void func_8007B570(s16 arg0, s16 arg1, s16 arg2, S8 arg3, u8 arg5, u8 arg6, u8 arg7,
                   u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12) {
    func_8007FB44(arg0, arg1, arg2, &arg3);
    arg3.b = arg12;
    func_80081320(arg0, arg1, arg2, &arg3);
}
