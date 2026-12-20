s32 resolveActorBoxCollision(void *, void *);
void calcAtdWorldPos(void *, void *);

extern void **ppEnemyEnd;
extern void *pEnemy[];

void func_800355C4(void *arg0) {
    void **p;
    void *e;
    s16 flags;
    u32 bit;

    calcAtdWorldPos(arg0, (u8 *)arg0 + 0x38);
    *(u8 *)((u8 *)arg0 + 0xD) = 0xFF;
    bit = 0x8000;
    flags = 0;
    for (p = pEnemy; p != ppEnemyEnd; p++) {
        e = *p;
        if (arg0 != e && (*(u32 *)e & 1) && resolveActorBoxCollision(e, arg0) != 0) {
            flags |= bit;
        }
        bit >>= 1;
    }
    *(s16 *)((u8 *)arg0 + 0xE) = flags;
}
