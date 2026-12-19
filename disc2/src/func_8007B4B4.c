/* identical to func_8007B4FC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad[1];
    u8 f1;
    u8 pad1[0x24 - 0x2];
    u8 f24;
    u8 pad2[0x28 - 0x25];
} S784;

void func_8007FB44(s16, s16, s16, S784 *);
void func_80081320(s16, s16, s16, S784 *);
void func_800812E0(void);
void func_80081300(void);

void func_8007B4B4(s16 arg0, s16 arg1, s16 arg2, S784 s) {
    u8 tmp;

    tmp = s.f24;
    func_8007FB44(arg0, arg1, arg2, &s);
    s.f1 = tmp;
    func_80081320(arg0, arg1, arg2, &s);
    if (tmp == 0) {
        func_800812E0();
    } else if (tmp == 4) {
        func_80081300();
    }
}
