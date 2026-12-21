/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 vabTransCompleted(s16);                             /* extern */

/* Waits for the VAB SPU transfer to complete (when wait is set) and returns its status: 1 idle/done, 0 busy. */ s16 vabWaitTransferComplete(s16 wait) {
    return vabTransCompleted(wait);
}
