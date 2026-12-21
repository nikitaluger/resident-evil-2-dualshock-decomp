typedef struct {
    unsigned char pad[2];
    unsigned char Time;
    unsigned char pad2[5];
} SSEQUENCE;

typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2;
    unsigned char timer;         /* 0x03 countdown before the next animation step */
    unsigned char pad4[0x14];
    unsigned short beFlag;       /* 0x1A behaviour/state flags */
    unsigned char pad1A[6];
    unsigned char animTime;      /* 0x20 current animation frame time */
    unsigned char animId;        /* 0x21 current animation counter */
    unsigned char pad22[0x70 - 0x22];
    SSEQUENCE *pAnimSeq;         /* 0x70 animation sequence table */
} ESP_WORK;

extern ESP_WORK *gEspCurrent;

int Rnd(void);

/**
 * Drives the current ESP effect's idle animation: counts the timer down and,
 * when the animation counter reaches its end value, restarts it at the loop
 * entry and reloads its frame time; once the timer expires it re-arms the
 * effect flags and picks a new random delay.
 */
void updateEspCurrentAnimTimer(void) {

    if (gEspCurrent->timer != 0) {
        gEspCurrent->timer--;
        if (gEspCurrent->animId == 0x12) {
do {
            gEspCurrent->beFlag = 0x8000;
            gEspCurrent->animId = 0x0B;
            { SSEQUENCE *pAnim = gEspCurrent->pAnimSeq + gEspCurrent->animId; gEspCurrent->animTime = pAnim->Time; }
} while (0);
}
    } else {
        gEspCurrent->beFlag = 0xB803;
        gEspCurrent->timer = (unsigned char) (Rnd() % 30 + 60);
    }
}
