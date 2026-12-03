/* Update proximity state for the first player in range. */

extern unsigned char D_001E4090[];
extern int func_16C780(char *actor, char *player);
extern void func_16C330(unsigned char *actor, unsigned char *player);
extern void *func_112CE8(int index);

int func_16C828(void *actor)
{
    void *player = D_001E4090;
    unsigned int i;

    if (func_16C780(actor, player)) {
found:
        func_16C330(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112CE8(i);
        if (player != 0 && func_16C780(actor, player))
            goto found;
    }
    return 0;
}
