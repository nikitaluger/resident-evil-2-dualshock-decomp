extern s32 gCdModuleFileId[];
extern s32 gCdModuleEntry[];
extern s32 *gCdModuleBufferPtr[];
extern char D_80010AD0[];

s32 CdRead(s32, s32, s32, char *);
void setCdAsyncSlotEntry(s32, s32);

/**
 * Loads module number `module` from the CD into its destination buffer, then registers that module's
 * entry point in CD async slot `slot` and returns the byte count reported by CdRead. Used by the
 * title, memory-card, select and main-loop code to bring overlays in on demand.
 */
s32 loadCdModule(s32 slot, s32 module) {
    s32 bytesRead = CdRead(gCdModuleFileId[module * 3], *gCdModuleBufferPtr[module * 3], 0, D_80010AD0);
    setCdAsyncSlotEntry(slot, gCdModuleEntry[module * 3]);
    return bytesRead;
}
