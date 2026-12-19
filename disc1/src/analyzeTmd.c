s32 getDebugPrintLevel(void);
s32 biosA0Printf();
extern s32 sTmdAnalyzingMsg;
extern s32 sTmdObjectMsg;
extern s32 sTmdVertMsg;
extern s32 sTmdNormMsg;
extern s32 sTmdPrimMsg;

/** Debug dump of one object of a TMD model. arg0 points at the model header
 * (id, flags, nobj) whose object table starts at +0xC and arg1 selects the
 * object. When the debug print level is 2, prints the header and the object's
 * vertex/normal/primitive offsets and counts. Always writes the absolute
 * vertex, normal and primitive addresses through arg3/arg4/arg2 and returns
 * the primitive count. */
s32 analyzeTmd(void *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    s32 objectTable;
    void *objectA;
    void *objectB;
    void *objectC;
    void *objectD;
    objectTable = arg0 + 0xC;
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&sTmdAnalyzingMsg);
    }
    if (getDebugPrintLevel() == 2) {
        biosA0Printf(&sTmdObjectMsg, *(s32 *)((s8 *)arg0 + 0), *(s32 *)((s8 *)arg0 + 4), *(s32 *)((s8 *)arg0 + 8), arg1);
    }
    if (getDebugPrintLevel() == 2) {
        objectA = (arg1 * 0x1C) + objectTable;
        biosA0Printf(&sTmdVertMsg, *(s32 *)((s8 *)objectA + 0), *(s32 *)((s8 *)objectA + 4));
    }
    if (getDebugPrintLevel() == 2) {
        objectB = (arg1 * 0x1C) + objectTable;
        biosA0Printf(&sTmdNormMsg, *(s32 *)((s8 *)objectB + 8), *(s32 *)((s8 *)objectB + 0xC));
    }
    if (getDebugPrintLevel() == 2) {
        objectC = (arg1 * 0x1C) + objectTable;
        biosA0Printf(&sTmdPrimMsg, *(s32 *)((s8 *)objectC + 0x10), *(s32 *)((s8 *)objectC + 0x14));
    }
    objectD = ((arg1 * 8 - arg1) * 4) + objectTable;
    *arg3 = objectTable + *(s32 *)((s8 *)objectD + 0);
    *arg4 = objectTable + *(s32 *)((s8 *)objectD + 8);
    *arg2 = objectTable + *(s32 *)((s8 *)objectD + 0x10);
    return *(s32 *)((s8 *)objectD + 0x14);
}
