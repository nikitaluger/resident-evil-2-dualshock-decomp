/* identical to func_80036CF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char UCHAR;
typedef char CHAR;

int PCopen(CHAR *, int, int);

void func_80036D14(void) {
    UCHAR tim_file[31] = "d:/bio2/room/data/tetubox1.tim";
    UCHAR tmd_file[31] = "d:/bio2/room/data/tetubox1.tm2";

    return;
    PCopen((CHAR *) tim_file, 0, 0);
}
