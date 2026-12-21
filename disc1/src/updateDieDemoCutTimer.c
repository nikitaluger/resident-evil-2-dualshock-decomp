/* Partial death-demo work view used here: the current cut number and the
 * frame countdown before the cut advances. */
typedef struct {
    u8 pad0[0x1B6];
    u16 cutNo;    /* 0x1B6: current death-demo cut */
    u8 pad1B8[0x34];
    u16 waitCtr;  /* 0x1EC: frames left before the cut advances */
} DieDemoCutWork;
extern DieDemoCutWork dieDemo;

/* Counts down the death-demo cut wait timer; when it expires, advances to the next cut. */
void updateDieDemoCutTimer(void) {
    u16 wait;

    wait = dieDemo.waitCtr - 1;
    dieDemo.waitCtr = wait;
    if ((s16) wait < 0) {
        dieDemo.cutNo++;
    }
}
