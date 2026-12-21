/* identical to firstfileHook in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct device_table {
    char *dt_string; int dt_type; int dt_bsize; char *dt_desc;
    int (*dt_init)(); int (*dt_open)(); int (*dt_strategy)(); int (*dt_close)();
    int (*dt_ioctl)(); int (*dt_read)(); int (*dt_write)(); int (*dt_delete)();
    int (*dt_undelete)(); int (*dt_firstfile)(); int (*dt_nextfile)(); int (*dt_format)();
    int (*dt_cd)(); int (*dt_rename)(); int (*dt_remove)(); int (*dt_else)();
};
struct DIRENTRY;
extern int biosStrcmp(char *, char *);
extern struct DIRENTRY *deviceFirstfile(char *, struct DIRENTRY *);
extern int (*savedFirstfileHandler)();
extern signed char deviceNameBuffer;
#define DEVTAB (*(struct device_table **)0x150)
#define DEVTAB_SIZE (*(unsigned int *)0x154)
static inline void setFirstfile(char *name, int (*func)())
{
    struct device_table *d;
    struct device_table *tmp_end;
    struct device_table *end;
    int n;
    d = DEVTAB;
    n = DEVTAB_SIZE / sizeof(struct device_table);
    empty_barrier();
    tmp_end = d + n;
    if (d < tmp_end) {
        empty_barrier();
        end = tmp_end;
        do {
            if (d->dt_string != 0 && biosStrcmp(d->dt_string, (char *)(dev_hi95b() + 0x4038)) == 0) {
                d->dt_firstfile = func;
                break;
            }
            d++;
        } while (d < end);
    }
}
/**
 * BIOS first-file hook: makes sure the file descriptor is non-zero, reinstalls the saved first-file
 * handler on the device entry whose name matches the device buffer, then forwards the call to that
 * saved handler and returns its result.
 */
int firstfileHook(int *fd, int a1, int a2)
{
    if (*fd == 0) {
        *fd = 1;
    }
    setFirstfile((char *)&deviceNameBuffer, savedFirstfileHandler);
    do { return savedFirstfileHandler(fd, a1, a2); } while (0);
}
