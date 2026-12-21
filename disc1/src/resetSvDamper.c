/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 svDamper;

/* Clears the SPU voice damper (svDamper = 0, damper off). */ void resetSvDamper(void) {
    svDamper = 0;
}
