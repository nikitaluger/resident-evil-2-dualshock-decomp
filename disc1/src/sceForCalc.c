typedef struct {
    u8 pad0[2];
    s8 Sub_ctr;
    u8 pad1;
    u8 Ifel_ctr[4];
    s8 Loop_ctr[4];
    u8 Loop_if_class[4][4];
    u8 *Data;
    u8 *Lstack[4][4];
    u8 *Lbreak[4][4];
    s16 Lcnt[8][4];
} SCE_TASK;

typedef struct {
    u16 unk0;
    s16 Ofs;
} FOR2;

extern s16 gSceWorkVars[];

/**
 * SCE FOR instruction that starts a counted loop using a calc work value from gSceWorkVars; pushes loop
 * state when the count is non-zero, otherwise skips past the loop body.
 */
u32 sceForCalc(SCE_TASK *task) {
    register u32 offset;
    register u32 Sub_ctr;
    register u32 Loop_ctr;
    register u8 *data;

    data = task->Data;
    Sub_ctr = task->Sub_ctr;
    if (gSceWorkVars[data[5]]) {
        Loop_ctr = ++task->Loop_ctr[Sub_ctr];
        offset = ((FOR2 *) data)->Ofs;
        task->Lcnt[Sub_ctr][Loop_ctr] = gSceWorkVars[data[5]];
        task->Data = data += 6;
        task->Lbreak[Sub_ctr][Loop_ctr] = data + offset;
        task->Lstack[Sub_ctr][Loop_ctr] = data;
        task->Loop_if_class[Sub_ctr][Loop_ctr] = task->Ifel_ctr[Sub_ctr];
    } else {
        offset = ((FOR2 *) data)->Ofs;
        task->Data = data + offset + 6;
    }
    return 1;
}
