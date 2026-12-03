/* Update proximity state for the first player in range. */

extern unsigned char D_001E4410[];
extern int func_171478(char *actor, char *player);
extern void func_171028(unsigned char *actor, unsigned char *player);
extern void *func_111AA0(int index);

int func_171520(void *actor)
{
    void *player = D_001E4410;
    unsigned int i;

    if (func_171478(actor, player)) {
found:
        func_171028(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_111AA0(i);
        if (player != 0 && func_171478(actor, player))
            goto found;
    }
    return 0;
}
