void dsCQEnqueue(s32, s32, s32, s32);

/* Enqueues a Ds command: masks the type to a byte, with no callback or retry. */ void dsEnqueueCommand(s32 type, s32 name) {
    dsCQEnqueue(type & 0xFF, name, 0, 0);
}
