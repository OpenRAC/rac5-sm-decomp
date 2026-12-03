/* Apply the resource action to the first player that passes the check. */
struct ResourceSearchObject;

extern unsigned char D_001E4090[];
extern int func_16D208(struct ResourceSearchObject *actor, struct ResourceSearchObject *player);
extern void func_16CE60(char *actor, char *player);
extern void *func_112CE8(int index);

int func_16D330(void *actor)
{
    void *player = D_001E4090;
    unsigned int i;

    if (func_16D208(actor, player)) {
found:
        func_16CE60(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112CE8(i);
        if (player != 0 && func_16D208(actor, player))
            goto found;
    }
    return 0;
}
