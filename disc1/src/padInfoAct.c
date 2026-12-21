extern void *(*getPadPort)(void);

/**
 * Returns controller actuator information for the current pad port (PSX LIBPAD PadInfoAct).
 * If actuatorIndex is negative, returns the number of actuators; otherwise returns the selected
 * field (1=function, 2=sub, 3=size, 4=curr, 5=sign) from the actuator descriptor, or 0 if unavailable.
 */
u8 padInfoAct(s32 port, s32 actuatorIndex, s32 field) {
    u8 *portState;
    u8 *actuator;

    portState = getPadPort();
    if (actuatorIndex < 0) {
        return portState[0xE9];
    }
    if (actuatorIndex < (s32)portState[0xE9]) {
        actuator = *(u8 **)(portState + 4) + actuatorIndex * 5;
        switch (field - 1) {
        case 0: return actuator[0];
        case 1: return actuator[1];
        case 2: return actuator[2];
        case 3: return actuator[3];
        case 4: return actuator[4];
        }
    }
    return 0;
}
