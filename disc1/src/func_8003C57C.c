typedef struct {
    unsigned char pad[5];
    unsigned char Routine_1;
    unsigned char pad6[0x108 - 6];
    void *pKan_t_ptr;
    unsigned char pad10C[0x17C - 0x10C];
    void *pSeq_t_ptr;
} ENEMY_WORK;

extern int gKeyHeld;
extern int gKeyTrigger;
extern void (*D_800A4054[])();
extern void (*D_800A4084[])();

void func_8003C57C(ENEMY_WORK *pEm, unsigned int Kan, unsigned int Seq) {
    D_800A4054[pEm->Routine_1](pEm, gKeyHeld, gKeyTrigger);
    D_800A4084[pEm->Routine_1](pEm, (unsigned int) pEm->pKan_t_ptr, (unsigned int) pEm->pSeq_t_ptr);
}
