/** Relocates a TMD object table in place: for each of the nObj 7-word
 *  entries, adds the table's base address to its four address fields
 *  (vertex, normal, primitive and trailing pointer). */
void relocateTmdObjectTable(s32 *pTmdInfo) {
    s32 nObj;
    s32 base;
    s32 *pObj;

    nObj = pTmdInfo[1];
    pObj = pTmdInfo + 2;
    base = (s32)pObj;
    do {
        pObj[0] += base;
        pObj[2] += base;
        pObj[4] += base;
        pObj[6] += base;
        pObj += 7;
    } while (--nObj);
}
