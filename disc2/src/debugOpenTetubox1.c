/* identical to func_80036CF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef char CHAR;

int PCopen(CHAR *, int, int);

/**
 * PC-build debug leftover: it fills two stack buffers with the tetubox1 texture paths and then returns
 * before the PCopen call, so on the console it does nothing.
 */
void debugOpenTetubox1(void) {
    UCHAR timPath[31] = "d:/bio2/room/data/tetubox1.tim";
    UCHAR tm2Path[31] = "d:/bio2/room/data/tetubox1.tm2";

    return;
    PCopen((CHAR *) timPath, 0, 0);
}
