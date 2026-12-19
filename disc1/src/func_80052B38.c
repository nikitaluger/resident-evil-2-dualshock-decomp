extern u8 D_800D8CD0[];
extern u8 D_800A7400[];
extern void *D_800CE334;
typedef struct {
    void *list[1];
    u8 pad_list_end[0x4433 - 4];
    u8 result;
} Glob80052B38;
extern Glob80052B38 D_800CFE18;

void func_80052B38(void) {
    s32 flag;
    s32 i;
    u8 *keyp;
    u8 *pairs;
    u8 *other;
    u8 *key2p;
    u8 *keyp2;
    s32 keylow;
    u8 cur;
    u8 k2;
    void **list;
    void **endp;
    s32 one;
    s32 term;
    void *obj;
    s32 w;
    s8 f;

    keyp = D_800D8CD0;
    if (*(u16 *)keyp != 0)
    {
        flag = 0;
        i = 0;
    }
    else
    {
        goto fail;
    }
    pairs = D_800A7400;
    cur = *pairs;
    keylow = *keyp;
    if ((cur & 0xFF) != 0xFF)
    {
        key2p = keyp + 1;
        term = 0xFF;
        other = pairs + 1;
        do
        {
            if ((cur & 0xFF) == keylow)
            {
                k2 = *key2p;
                if (k2 == 0)
                {
                    goto found;
                }
                if (k2 == *other)
                {
                    goto found;
                }
            }
            if (*other == keylow)
            {
                k2 = *key2p;
                if (k2 == 0)
                {
                    flag = 1;
                    goto found;
                }
                if (k2 == (cur & 0xFF))
                {
                    flag = 1;
                    goto found;
                }
            }
            other += 2;
            pairs += 2;
            cur = *pairs;
            i += 1;
        } while (cur != term);
        D_800CFE18.result = 0xFF;
        return;
    }
fail:
    D_800CFE18.result = 0xFF;
    return;
found:
    D_800CFE18.result = i;
    list = D_800CFE18.list;
    if (D_800CE334 != (void *)list)
    {
        keyp2 = D_800D8CD0;
        one = 1;
        endp = (void **)((u8 *)&D_800CFE18.result - 0x5F17);
        do
        {
            obj = *list;
            w = *(s32 *)obj;
            if (w & 1)
            {
                f = *(s8 *)((u8 *)obj + 0x1FA);
                if (f == *keyp2)
                {
                    if (flag == one)
                    {
                        *(s32 *)obj = w | 0x2000;
                    }
                }
                else if (f == keyp2[1])
                {
                    if (flag == 0)
                    {
                        *(s32 *)obj = w | 0x2000;
                    }
                }
            }
            list += 1;
        } while (list != (void *)*endp);
    }
}
