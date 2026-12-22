s32 setupPadSlotAssignment(); /* extern */
extern s32 (*gPadWritePort)();

/**
 * Psy-Q PadSetActAlign: hands the actuator-alignment table to the pad driver for
 * the active port (the port argument is unused; gPadWritePort supplies the work
 * area). Returns the setup result in $v0, which the caller tests.
 */
s32 padSetActAlign(s32 port, s32 actAlign) {
    return setupPadSlotAssignment(gPadWritePort(), actAlign);
}
