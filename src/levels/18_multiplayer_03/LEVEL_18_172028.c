/* Apply the resource action to the first player that passes the check. */
struct ResourceSearchObject;

extern unsigned char D_001E4410[];
extern int func_171F00(struct ResourceSearchObject *actor, struct ResourceSearchObject *player);
extern void func_171B58(char *actor, char *player);
extern void *func_111AA0(int index);

int func_172028(void *actor)
{
    void *player = D_001E4410;
    unsigned int i;

    if (func_171F00(actor, player)) {
found:
        func_171B58(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_111AA0(i);
        if (player != 0 && func_171F00(actor, player))
            goto found;
    }
    return 0;
}
