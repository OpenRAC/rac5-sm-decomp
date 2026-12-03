/* Apply the resource action to the first player that passes the check. */
struct ResourceSearchObject;

extern unsigned char D_001E4210[];
extern int func_16E0C0(struct ResourceSearchObject *actor, struct ResourceSearchObject *player);
extern void func_16DD18(char *actor, char *player);
extern void *func_113490(int index);

int func_16E1E8(void *actor)
{
    void *player = D_001E4210;
    unsigned int i;

    if (func_16E0C0(actor, player)) {
found:
        func_16DD18(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_113490(i);
        if (player != 0 && func_16E0C0(actor, player))
            goto found;
    }
    return 0;
}
