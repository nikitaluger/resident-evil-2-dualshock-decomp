/* identical to func_800565A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

void *getWorkMatrix(signed char, signed char);
void espCall(unsigned int, short, void *, SVECTOR *);

/**
 * Executes a script ESP call command: reads effect id/matrix/position from the SCE stream, calls
 * espCall, then advances the stream.
 */
int sceExecEspCall(SCE_TASK *task) {
    unsigned char *data;
    unsigned int idWord;
    int param;
    SVECTOR pos;
    void *matrix;

    data = task->Data;
    idWord = *(unsigned short *) (data + 2);
    param = *(unsigned short *) (data + 4);
    matrix = getWorkMatrix(param & 0xFF, param >> 8);
    param = *(unsigned short *) (data + 6);
    pos.vx = *(unsigned short *) (data + 8);
    pos.vy = *(unsigned short *) (data + 10);
    pos.vz = *(unsigned short *) (data + 12);
    espCall((idWord << 24) | ((idWord >> 8) << 16) | param, *(short *) (data + 14), matrix, &pos);
    task->Data = data + 16;
    return 1;
}
