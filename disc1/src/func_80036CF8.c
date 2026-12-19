typedef unsigned char UCHAR;
typedef char CHAR;

int PCopen(CHAR *, int, int);

void func_80036CF8(void) {
    UCHAR tim_file[31] = "d:/bio2/room/data/tetubox1.tim";
    UCHAR tmd_file[31] = "d:/bio2/room/data/tetubox1.tm2";

    return;
    PCopen((CHAR *) tim_file, 0, 0);
}
