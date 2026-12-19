/* identical to func_8001844C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct Mat8 {
    s32 w[8];
};

struct Local {
    s32 pre[8];
    struct Mat8 mat;
    s32 post[16];
};

void func_8008E1AC(void *arg0, void *arg1);
void func_8002CEB0(s32 *arg0, s32 *arg1, s32 *arg2);
void func_80018728(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

void func_8001844C(void *arg0) {
    struct Local loc;
    void *temp_s2;
    void *temp_s3;
    void *temp_s7;
    s32 *pMat;
    s32 *temp_s0;
    s16 temp_a0;
    s16 var_s1;

    temp_s7 = *(void **)((u8 *)arg0 + 0x198);
    temp_s2 = temp_s7;
    temp_s3 = (u8 *)temp_s7 + 0x560;
    temp_s7 = (u8 *)temp_s7 + 0xA14;
    if (!(*(s32 *)arg0 & 0x40000)) {
        func_8008E1AC((u8 *)arg0 + 0x74, (u8 *)arg0 + 0x24);
    }
    pMat = loc.mat.w;
    func_8002CEB0((s32 *)((u8 *)arg0 + 0x24), (s32 *)((u8 *)temp_s2 + 0x18), pMat);
    temp_s0 = (s32 *)((u8 *)temp_s3 + 0x48);
    func_8002CEB0(pMat, (s32 *)((u8 *)temp_s3 + 0x18), temp_s0);
    temp_a0 = *(u16 *)((u8 *)temp_s3 + 0x6A) + (*(u16 *)((u8 *)arg0 + 0x76) + *(u16 *)((u8 *)temp_s2 + 0x6A));
    *(u16 *)((u8 *)temp_s2 + 0x6C) &= 0xFFF;
    if (*(u8 *)((u8 *)arg0 + 0x1C0) & 1) {
        var_s1 = temp_a0;
    } else {
        var_s1 = *(u16 *)((u8 *)temp_s3 + 0x98) + temp_a0;
    }
    func_80018728(temp_s7, temp_s0, 0x190, 0x64, 0x28, 2, 0, 0x190, 0x64, 0x18, 4, 0, (s32)var_s1);
    func_80018728((u8 *)temp_s7 + 0xAC, (s32 *)((u8 *)temp_s7 + 0x48), 0x15E, 0, 0x30, 4, 0x96, 0x96, 0, 0x18, 6, 0, (s32)var_s1);
    func_80018728((u8 *)temp_s7 + 0x158, (s32 *)((u8 *)temp_s7 + 0xF4), 0x12C, 0, 0x30, 4, 0, 0x96, 0, 0x18, 6, 0, (s32)var_s1);
    func_80018728((u8 *)temp_s7 + 0x204, (s32 *)((u8 *)temp_s7 + 0x1A0), 0xFA, 0, 0x30, 4, 0, 0x64, 0, 0x18, 6, 0, (s32)var_s1);
}
