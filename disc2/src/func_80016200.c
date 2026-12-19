/* identical to func_80016200 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct MATRIX8 {
    s32 w[8];
};
struct PARTS_W {
    u8 pad0[0x18];
    s32 M[8];
    u8 pad1[0x10];
    s32 Workm[8];
    u8 pad2[0x44];
};
void func_8002CEB0(s32 *arg0, s32 *arg1, s32 *arg2);
u32 func_8008D2AC(s32 arg0);
void func_8008E1AC(u8 *arg0, s32 *arg1);

void func_80016200(u8 *pEm, u32 Mode, u32 Foot_no) {
    struct PARTS_W *pP_ptr;
    struct MATRIX8 Mat;
    s32 x;
    s32 z;

    pP_ptr = (struct PARTS_W *)*(s32 *)(pEm + 0x198);
    func_8008E1AC(pEm + 0x74, (s32 *)(pEm + 0x24));
    func_8002CEB0((s32 *)(pEm + 0x24), pP_ptr->M, Mat.w);
    func_8002CEB0(Mat.w, pP_ptr[1].M, Mat.w);
    pP_ptr += Foot_no * 3 + 4;
    func_8002CEB0(Mat.w, pP_ptr[-2].M, Mat.w);
    func_8002CEB0(Mat.w, pP_ptr[-1].M, Mat.w);
    func_8002CEB0(Mat.w, pP_ptr->M, Mat.w);
    if (Mode == 0) {
        *(s32 *)(pEm + 0x38) = *(s32 *)(pEm + 0x38) - (Mat.w[5] - pP_ptr->Workm[5]);
        *(s32 *)(pEm + 0x40) = *(s32 *)(pEm + 0x40) - (Mat.w[7] - pP_ptr->Workm[7]);
    } else {
        x = Mat.w[5] - pP_ptr->Workm[5];
        z = Mat.w[7] - pP_ptr->Workm[7];
        *(s16 *)(pEm + 0x144) = func_8008D2AC(x * x + z * z);
    }
}
