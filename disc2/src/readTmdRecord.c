s32 parseTmdPrimitive();
extern s32 g_pTmdVertex;
extern s32 g_pTmdNormal;
extern s32 g_pTmdPrim;
typedef struct { u8 pad_0[0x20]; u16 f20; u16 f22; u16 f24; u8 pad_26[0x2]; u16 f28; u16 f2A; u16 f2C; u8 pad_2E[0x2]; u16 f30; u16 f32; u16 f34; u8 pad_36[0x2]; u16 f38; u16 f3A; u16 f3C; u16 f3E; u16 f40; u16 f42; u16 f44; u8 pad_46[0x2]; u16 f48; u16 f4A; u16 f4C; u8 pad_4E[0x2]; u16 f50; u16 f52; u16 f54; u8 pad_56[0x2]; u16 f58; u16 f5A; u16 f5C; u8 pad_5E[0x2]; s32 f60; s32 f64; u16 f68; u16 f6A; u16 f6C; u16 f6E; u16 f70; u16 f72; u16 f74; u16 f76; } PtrRec_arg0;
/**
 * Parses the TMD primitive packet at g_pTmdPrim into pRecord and advances the primitive cursor, then
 * expands the record's vertex and normal indices through g_pTmdVertex/g_pTmdNormal into resolved
 * coordinates. Returns pRecord, or 0 when the primitive type is unknown.
 */
void *readTmdRecord(void *pRecord) {
    eval930_temp(); void *var_v0; eval930_f54v(); eval930_f58v();

    temp_v0 = parseTmdPrimitive(g_pTmdPrim, pRecord);
    var_v0 = 0;
    if (temp_v0 < 0) return 0;
    ((PtrRec_arg0 *)pRecord)->f60 = (s32)g_pTmdVertex;
    ((PtrRec_arg0 *)pRecord)->f64 = (s32)g_pTmdNormal;
    ((PtrRec_arg0 *)pRecord)->f40 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f70*8 + g_pTmdNormal);
    ((PtrRec_arg0 *)pRecord)->f42 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f70*8 + g_pTmdNormal + 2);
    ((PtrRec_arg0 *)pRecord)->f44 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f70*8 + g_pTmdNormal + 4);
    ((PtrRec_arg0 *)pRecord)->f48 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f72*8 + g_pTmdNormal);
    ((PtrRec_arg0 *)pRecord)->f4A = *(u16 *)(((PtrRec_arg0 *)pRecord)->f72*8 + g_pTmdNormal + 2);
    ((PtrRec_arg0 *)pRecord)->f4C = *(u16 *)(((PtrRec_arg0 *)pRecord)->f72*8 + g_pTmdNormal + 4);
    ((PtrRec_arg0 *)pRecord)->f50 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f74*8 + g_pTmdNormal);
    ((PtrRec_arg0 *)pRecord)->f52 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f74*8 + g_pTmdNormal + 2);
    f54v = *(u16 *)(((PtrRec_arg0 *)pRecord)->f74*8 + g_pTmdNormal + 4);
    ((PtrRec_arg0 *)pRecord)->f54 = f54v;
    {
        eval930_upd_local();
        u1 = g_pTmdPrim;
        f58v = *(u16 *)(((PtrRec_arg0 *)pRecord)->f76*8 + g_pTmdNormal);
        u1 += temp_v0;
        g_pTmdPrim = u1;
        ((PtrRec_arg0 *)pRecord)->f58 = f58v;
        empty_barrier();
    }
    ((PtrRec_arg0 *)pRecord)->f5A = *(u16 *)(((PtrRec_arg0 *)pRecord)->f76*8 + g_pTmdNormal + 2);
    ((PtrRec_arg0 *)pRecord)->f5C = *(u16 *)(((PtrRec_arg0 *)pRecord)->f76*8 + g_pTmdNormal + 4);
    ((PtrRec_arg0 *)pRecord)->f20 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f68*8 + g_pTmdVertex);
    ((PtrRec_arg0 *)pRecord)->f22 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f68*8 + g_pTmdVertex + 2);
    ((PtrRec_arg0 *)pRecord)->f24 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f68*8 + g_pTmdVertex + 4);
    ((PtrRec_arg0 *)pRecord)->f28 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6A*8 + g_pTmdVertex);
    ((PtrRec_arg0 *)pRecord)->f2A = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6A*8 + g_pTmdVertex + 2);
    ((PtrRec_arg0 *)pRecord)->f2C = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6A*8 + g_pTmdVertex + 4);
    ((PtrRec_arg0 *)pRecord)->f30 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6C*8 + g_pTmdVertex);
    ((PtrRec_arg0 *)pRecord)->f32 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6C*8 + g_pTmdVertex + 2);
    ((PtrRec_arg0 *)pRecord)->f34 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6C*8 + g_pTmdVertex + 4);
    ((PtrRec_arg0 *)pRecord)->f38 = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6E*8 + g_pTmdVertex);
    ((PtrRec_arg0 *)pRecord)->f3A = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6E*8 + g_pTmdVertex + 2);
    ((PtrRec_arg0 *)pRecord)->f3C = *(u16 *)(((PtrRec_arg0 *)pRecord)->f6E*8 + g_pTmdVertex + 4);
    return pRecord;
}
