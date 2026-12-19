/* identical to func_8003C57C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[5];
    unsigned char Routine_1;
    unsigned char pad6[0x108 - 6];
    void *pKan_t_ptr;
    unsigned char pad10C[0x17C - 0x10C];
    void *pSeq_t_ptr;
} ENEMY_WORK;

extern int D_800CE2C4;
extern int D_800CE2C8;
extern void (*D_800A4010[])();
extern void (*D_800A4040[])();

void func_8003C598(ENEMY_WORK *pEm, unsigned int Kan, unsigned int Seq) {
    D_800A4010[pEm->Routine_1](pEm, D_800CE2C4, D_800CE2C8);
    D_800A4040[pEm->Routine_1](pEm, (unsigned int) pEm->pKan_t_ptr, (unsigned int) pEm->pSeq_t_ptr);
}
