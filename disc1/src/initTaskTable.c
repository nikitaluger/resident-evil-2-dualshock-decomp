extern unsigned char gTaskWork;
extern int gRandomSeed;

/* Initializes/resets a task work table (14 entries, stride 0x174) and resets gRandomSeed; called by initGameScenario. */ void initTaskTable(void) {
    unsigned int count;
    unsigned char *task;
    int minusOne;

    count = 14;
    minusOne = -1;
    task = &gTaskWork;
    do {
        count--;
        *(signed char *) (task - 5) = (signed char) count;
        *(signed char *) (task - 7) = 0;
        *(signed char *) (task - 6) = 0;
        *(signed char *) (task - 4) = minusOne;
        *(signed char *) task = minusOne;
        task += 0x174;
    } while (count != 0);
    gRandomSeed = 0x138201C3;
}
