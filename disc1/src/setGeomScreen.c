/* Wrapper that programs the GTE geometry screen center via the ctc2 $26 macro; called by camera, door, status-screen and die-demo render paths. */ void setGeomScreen(s32 screenCenter) {
    gte_SetGeomScreen_lib(screenCenter);
}
