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
void CompM(s32 *arg0, s32 *arg1, s32 *arg2);
u32 SquareRoot0(s32 arg0);
void RotMatrix(u8 *arg0, s32 *arg1);

void footSetPlayer(u8 *pEm, u32 Mode, u32 Foot_no) {
    struct PARTS_W *pP_ptr;
    struct MATRIX8 Mat;
    s32 x;
    s32 z;

    pP_ptr = (struct PARTS_W *)*(s32 *)(pEm + 0x198);
    RotMatrix(pEm + 0x74, (s32 *)(pEm + 0x24));
    CompM((s32 *)(pEm + 0x24), pP_ptr->M, Mat.w);
    CompM(Mat.w, pP_ptr[1].M, Mat.w);
    pP_ptr += Foot_no * 3 + 4;
    CompM(Mat.w, pP_ptr[-2].M, Mat.w);
    CompM(Mat.w, pP_ptr[-1].M, Mat.w);
    CompM(Mat.w, pP_ptr->M, Mat.w);
    if (Mode == 0) {
        *(s32 *)(pEm + 0x38) = *(s32 *)(pEm + 0x38) - (Mat.w[5] - pP_ptr->Workm[5]);
        *(s32 *)(pEm + 0x40) = *(s32 *)(pEm + 0x40) - (Mat.w[7] - pP_ptr->Workm[7]);
    } else {
        x = Mat.w[5] - pP_ptr->Workm[5];
        z = Mat.w[7] - pP_ptr->Workm[7];
        *(s16 *)(pEm + 0x144) = SquareRoot0(x * x + z * z);
    }
}
