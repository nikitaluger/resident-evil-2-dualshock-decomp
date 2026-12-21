/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char gEspSlots[];

/* Writes the state byte of ESP slot `slot` (gEspSlots[slot * 0x7C]); sibling of espWorkClearSlot/initEspWorkEntries which manage the ESP slot array. */ void setEspSlotState(s32 slot, s8 state) {
    *(gEspSlots + ((slot & 0xFFFF) * 0x7C)) = state;
}
