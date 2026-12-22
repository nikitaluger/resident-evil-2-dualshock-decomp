s32 biosMemcpy();
void *biosMemcpy(void *dst, const void *src, u32 len); /* extern */
extern DispEnv gActiveDispEnv;

/**
 * Psy-Q GetDispEnv: copies the active display environment (DISPENV) into the
 * caller's struct and returns it.
 */
DispEnv *getDispEnv(DispEnv *env) {
    biosMemcpy(env, &gActiveDispEnv, sizeof(DispEnv));
    return env;
}
