/* identical to func_80027160 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_8009DB40[];
extern s32 D_800CE2F0;
void *func_8008E1AC(void *arg0, void *arg1);
void func_8002CEB0(void *arg0, void *arg1, void *arg2);
void *func_8008DBBC(void *arg0, void *arg1);
void func_80076F40(void *arg0);
void func_8008DD4C(void *arg0);
u32 func_8002C83C(void *arg0, void *arg1);
void func_80027434(void *arg0, void *arg1, s32 arg2, void *arg3);
void func_80027FF0(void *arg0, void *arg1, s32 arg2, void *arg3);

typedef struct {
    s16 mat[9];
    s32 trans[3];
} FrameMat;

void func_80027160(void *arg0, void *arg1, u32 arg2, void *arg3) {
    s32 sp10[3];
    FrameMat fm;
    u8 *pElem48;
    u8 count;

    if (arg2 & 0x2000000) {
        func_8008E1AC((u8 *) arg0 + 0x74, fm.mat);
        if (arg2 & 0x1000000) {
            fm.trans[0] = *(s32 *) ((u8 *) arg0 + 0x38);
            fm.trans[1] = *(s32 *) ((u8 *) arg0 + 0x3C);
            fm.trans[2] = *(s32 *) ((u8 *) arg0 + 0x40);
            func_8002CEB0(*(void **) ((u8 *) arg0 + 0x80), fm.mat, (u8 *) arg0 + 0x24);
        } else {
            gte_SetRotMatrix(*(void **) ((u8 *) arg0 + 0x80));
            gte_ldsvc(fm.mat);
            gte_rtir();
            gte_stsvc((u8 *) arg0 + 0x24);
            gte_ldsvc(fm.mat + 1);
            gte_rtir();
            gte_stsvc((u8 *) arg0 + 0x26);
            gte_ldsvc(fm.mat + 2);
            gte_rtir();
            gte_stsvc((u8 *) arg0 + 0x28);
        }
    } else {
        func_8008E1AC((u8 *) arg0 + 0x74, (u8 *) arg0 + 0x24);
    }
    if (arg2 & 0x800) {
        sp10[0] = *(s16 *) ((u8 *) arg0 + 0x176);
        sp10[1] = *(s16 *) ((u8 *) arg0 + 0x176);
        sp10[2] = *(s16 *) ((u8 *) arg0 + 0x176);
        func_8008DBBC((u8 *) arg0 + 0x24, sp10);
    }
    func_80076F40((u8 *) arg1 + 0x5C);
    func_8008DD4C(D_8009DB40);
    count = *(u8 *) ((u8 *) arg0 + 0x107);
    if (func_8002C83C(arg3, *(void **) &D_800CE2F0) != 0 && (arg2 & 0x80000) == 0) {
        do {
            if (*(s32 *) arg1 & 1) {
                func_80027434(arg0, arg1, *(s32 *) arg1, (u8 *) arg1 + 0x48);
            }
            arg1 += 0xAC;
        } while (--count != 0);
    } else {
        pElem48 = (u8 *) arg1 + 0x48;
        do {
            if (*(s32 *) arg1 & 0x9000) {
                if (*(s32 *) arg1 & 1) {
                    func_80027434(arg0, arg1, *(s32 *) arg1, pElem48);
                }
            } else if (*(s32 *) arg1 & 1) {
                func_80027FF0(arg0, arg1, *(s32 *) arg1, pElem48);
            }
            pElem48 += 0xAC;
            arg1 += 0xAC;
        } while (--count != 0);
    }
}
