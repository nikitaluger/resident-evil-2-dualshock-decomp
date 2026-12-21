extern s32 gCdModuleFileId[];
extern s32 gCdModuleEntry[];
extern s32 *gCdModuleBufferPtr[];
extern char D_80010AD8[];

s32 CdRead(s32, s32, s32, char *);
void startCdAsyncSlot(s32);

/**
 * Loads CD module `module` into its destination buffer and registers the module's entry point in the
 * current CD async slot. The module table is a flat array of three-word records (file id, entry point,
 * buffer pointer).
 */
void loadCdModuleCurrentSlot(s32 module) {
    CdRead(gCdModuleFileId[module * 3], *gCdModuleBufferPtr[module * 3], 0, D_80010AD8);
    startCdAsyncSlot(gCdModuleEntry[module * 3]);
}
