typedef struct {
    u8 pad[1];
    u8 f1;
    u8 pad1[0x24 - 0x2];
    u8 f24;
    u8 pad2[0x28 - 0x25];
} S784;

void svmGetToneAtr(s16, s16, s16, S784 *);
void setVagAtr(s16, s16, s16, S784 *);
void func_80081328(void);
void func_80081348(void);

void seqHandleDeMode(s16 arg0, s16 arg1, s16 arg2, S784 s) {
    u8 tmp;

    tmp = s.f24;
    svmGetToneAtr(arg0, arg1, arg2, &s);
    s.f1 = tmp;
    setVagAtr(arg0, arg1, arg2, &s);
    if (tmp == 0) {
        func_80081328();
    } else if (tmp == 4) {
        func_80081348();
    }
}
