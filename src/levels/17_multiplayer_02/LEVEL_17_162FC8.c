/* Update proximity state for the first player in range. */

extern unsigned char D_001D5390[];
extern int func_162F20(char *actor, char *player);
extern void func_162AD0(unsigned char *actor, unsigned char *player);
extern void *func_112478(int index);

int func_162FC8(void *actor)
{
    void *player = D_001D5390;
    unsigned int i;

    if (func_162F20(actor, player)) {
found:
        func_162AD0(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112478(i);
        if (player != 0 && func_162F20(actor, player))
            goto found;
    }
    return 0;
}
