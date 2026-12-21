/* Selects one rectangle edge component by direction: 0=left, 1=top, 2=right edge, 3=bottom. Reads from per-direction s16 edge data. Used by sca collision helpers. */ s32 scaDirToRectEdge(s32 dir, s16 *edgeData) {
    switch (dir) {
        case 0:
            return edgeData[0] + ((u16 *)edgeData)[2];
        case 1:
            return edgeData[1];
        case 2:
            return edgeData[0];
        case 3:
            return edgeData[1] + ((u16 *)edgeData)[3];
    }
}
