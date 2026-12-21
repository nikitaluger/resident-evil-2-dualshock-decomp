/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gSePriorityTable[];

/**
 * Decides whether a sound-effect request may play: looks up the current priority of that SE in
 * gSePriorityTable and returns 1 when the requested priority ranks higher (lower number), or ties it
 * with the extra bit set. Returns 0 otherwise.
 */
s32 sndSePriorityCheck(s32 seId, s32 priority) {
    s32 result;
    u32 newPriority;
    u8 curPriority;

    curPriority = *(gSePriorityTable + ((seId & 0xFF) * 2));
    newPriority = priority & 7;
    if (newPriority < curPriority) {
        return 1;
    }
    result = 0;
    if (curPriority == newPriority) {
        if (priority & 8) {
            result = 1;
        }
    }
    return result;
}


