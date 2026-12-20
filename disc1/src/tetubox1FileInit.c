typedef unsigned char UCHAR;
typedef char CHAR;

int PCopen(CHAR *, int, int);

/**
 * Debug leftover kept in the build: prepares the TIM/TM2 file paths for the
 * "tetubox1" room object and returns before opening them, so the PCopen call
 * below is unreachable.
 */
void tetubox1FileInit(void) {
    UCHAR timPath[31] = "d:/bio2/room/data/tetubox1.tim";
    UCHAR tm2Path[31] = "d:/bio2/room/data/tetubox1.tm2";

    return;
    PCopen((CHAR *) timPath, 0, 0);
}
