/* Apply the resource action to the first player that passes the check. */
struct ResourceSearchObject;

extern unsigned char D_001D5390[];
extern int func_1639A8(struct ResourceSearchObject *actor, struct ResourceSearchObject *player);
extern void func_163600(char *actor, char *player);
extern void *func_112478(int index);

int func_163AD0(void *actor)
{
    void *player = D_001D5390;
    unsigned int i;

    if (func_1639A8(actor, player)) {
found:
        func_163600(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112478(i);
        if (player != 0 && func_1639A8(actor, player))
            goto found;
    }
    return 0;
}
