/* Computes height from a SCE AOT type word: Type bits 6-10 scaled by 0x708, minus Type bits 11+ times 100. Called by plSetupLedgeClimb, scaCheckRectAxis, scaClipPositionToRect. */ int scaGetTypeHeight(void *scaDat) {
    unsigned short type;
    int level;

    type = *(unsigned short *) ((char *) scaDat + 0xA);
    level = ((type >> 6) & 0x1F) * 0x708;
    return (type >> 11) * -100 - level;
}
