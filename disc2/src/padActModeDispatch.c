typedef struct {
    u8 pad0[0x46];
    u8 actMode;
    u8 actParam;
    u8 actSubMode;
} PadActWork;

extern void padActPrepareCmd4C(PadActWork *, u8);
extern void padActPrepareCmd46(PadActWork *, u8);
extern void padActPrepareCmd47(PadActWork *, u8);
extern void padActPrepareCmd4B(PadActWork *);

/**
 * Dispatches a PAD actuator command setup based on the requested actuator mode.
 * Modes 2/3/4 prepare the corresponding command; mode 4 selects between two command variants.
 */
void padActModeDispatch(PadActWork *work) {
    switch (work->actMode) {
    case 2:
        padActPrepareCmd4C(work, work->actParam);
        break;
    case 3:
        padActPrepareCmd46(work, work->actParam);
        break;
    case 4:
        if (work->actSubMode == 0) {
            padActPrepareCmd47(work, work->actParam);
        } else {
            padActPrepareCmd4B(work);
        }
        break;
    }
}
