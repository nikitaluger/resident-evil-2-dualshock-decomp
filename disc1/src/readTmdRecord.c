s32 readTmdPacket();
extern s32 gTmdVertAddr;
extern s32 gTmdNormAddr;
extern s32 gTmdPrimAddr;
typedef struct { u8 pad_0[0x20]; u16 f20; u16 f22; u16 f24; u8 pad_26[0x2]; u16 f28; u16 f2A; u16 f2C; u8 pad_2E[0x2]; u16 f30; u16 f32; u16 f34; u8 pad_36[0x2]; u16 f38; u16 f3A; u16 f3C; u16 f3E; u16 f40; u16 f42; u16 f44; u8 pad_46[0x2]; u16 f48; u16 f4A; u16 f4C; u8 pad_4E[0x2]; u16 f50; u16 f52; u16 f54; u8 pad_56[0x2]; u16 f58; u16 f5A; u16 f5C; u8 pad_5E[0x2]; s32 f60; s32 f64; u16 f68; u16 f6A; u16 f6C; u16 f6E; u16 f70; u16 f72; u16 f74; u16 f76; } PtrRec_arg0;
/**
 * Reads a TMD record into the work structure, copies indexed vertex/normal table entries from the
 * loaded TMD data, and advances the TMD read cursor.
 */
void *readTmdRecord(void *arg0) {
    eval930_temp(); void *var_v0; eval930_f54v(); eval930_f58v();

    temp_v0 = readTmdPacket(gTmdPrimAddr, arg0);
    var_v0 = 0;
    if (temp_v0 < 0) return 0;
    ((PtrRec_arg0 *)arg0)->f60 = (s32)gTmdVertAddr;
    ((PtrRec_arg0 *)arg0)->f64 = (s32)gTmdNormAddr;
    ((PtrRec_arg0 *)arg0)->f40 = *(u16 *)(((PtrRec_arg0 *)arg0)->f70*8 + gTmdNormAddr);
    ((PtrRec_arg0 *)arg0)->f42 = *(u16 *)(((PtrRec_arg0 *)arg0)->f70*8 + gTmdNormAddr + 2);
    ((PtrRec_arg0 *)arg0)->f44 = *(u16 *)(((PtrRec_arg0 *)arg0)->f70*8 + gTmdNormAddr + 4);
    ((PtrRec_arg0 *)arg0)->f48 = *(u16 *)(((PtrRec_arg0 *)arg0)->f72*8 + gTmdNormAddr);
    ((PtrRec_arg0 *)arg0)->f4A = *(u16 *)(((PtrRec_arg0 *)arg0)->f72*8 + gTmdNormAddr + 2);
    ((PtrRec_arg0 *)arg0)->f4C = *(u16 *)(((PtrRec_arg0 *)arg0)->f72*8 + gTmdNormAddr + 4);
    ((PtrRec_arg0 *)arg0)->f50 = *(u16 *)(((PtrRec_arg0 *)arg0)->f74*8 + gTmdNormAddr);
    ((PtrRec_arg0 *)arg0)->f52 = *(u16 *)(((PtrRec_arg0 *)arg0)->f74*8 + gTmdNormAddr + 2);
    f54v = *(u16 *)(((PtrRec_arg0 *)arg0)->f74*8 + gTmdNormAddr + 4);
    ((PtrRec_arg0 *)arg0)->f54 = f54v;
    {
        eval930_upd_local();
        u1 = gTmdPrimAddr;
        f58v = *(u16 *)(((PtrRec_arg0 *)arg0)->f76*8 + gTmdNormAddr);
        u1 += temp_v0;
        gTmdPrimAddr = u1;
        ((PtrRec_arg0 *)arg0)->f58 = f58v;
        empty_barrier();
    }
    ((PtrRec_arg0 *)arg0)->f5A = *(u16 *)(((PtrRec_arg0 *)arg0)->f76*8 + gTmdNormAddr + 2);
    ((PtrRec_arg0 *)arg0)->f5C = *(u16 *)(((PtrRec_arg0 *)arg0)->f76*8 + gTmdNormAddr + 4);
    ((PtrRec_arg0 *)arg0)->f20 = *(u16 *)(((PtrRec_arg0 *)arg0)->f68*8 + gTmdVertAddr);
    ((PtrRec_arg0 *)arg0)->f22 = *(u16 *)(((PtrRec_arg0 *)arg0)->f68*8 + gTmdVertAddr + 2);
    ((PtrRec_arg0 *)arg0)->f24 = *(u16 *)(((PtrRec_arg0 *)arg0)->f68*8 + gTmdVertAddr + 4);
    ((PtrRec_arg0 *)arg0)->f28 = *(u16 *)(((PtrRec_arg0 *)arg0)->f6A*8 + gTmdVertAddr);
    ((PtrRec_arg0 *)arg0)->f2A = *(u16 *)(((PtrRec_arg0 *)arg0)->f6A*8 + gTmdVertAddr + 2);
    ((PtrRec_arg0 *)arg0)->f2C = *(u16 *)(((PtrRec_arg0 *)arg0)->f6A*8 + gTmdVertAddr + 4);
    ((PtrRec_arg0 *)arg0)->f30 = *(u16 *)(((PtrRec_arg0 *)arg0)->f6C*8 + gTmdVertAddr);
    ((PtrRec_arg0 *)arg0)->f32 = *(u16 *)(((PtrRec_arg0 *)arg0)->f6C*8 + gTmdVertAddr + 2);
    ((PtrRec_arg0 *)arg0)->f34 = *(u16 *)(((PtrRec_arg0 *)arg0)->f6C*8 + gTmdVertAddr + 4);
    ((PtrRec_arg0 *)arg0)->f38 = *(u16 *)(((PtrRec_arg0 *)arg0)->f6E*8 + gTmdVertAddr);
    ((PtrRec_arg0 *)arg0)->f3A = *(u16 *)(((PtrRec_arg0 *)arg0)->f6E*8 + gTmdVertAddr + 2);
    ((PtrRec_arg0 *)arg0)->f3C = *(u16 *)(((PtrRec_arg0 *)arg0)->f6E*8 + gTmdVertAddr + 4);
    return arg0;
}
