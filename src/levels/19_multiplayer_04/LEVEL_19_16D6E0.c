/* Update proximity state for the first player in range. */

extern unsigned char D_001E4210[];
extern int func_16D638(char *actor, char *player);
extern void func_16D1E8(unsigned char *actor, unsigned char *player);
extern void *func_113490(int index);

int func_16D6E0(void *actor)
{
    void *player = D_001E4210;
    unsigned int i;

    if (func_16D638(actor, player)) {
found:
        func_16D1E8(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_113490(i);
        if (player != 0 && func_16D638(actor, player))
            goto found;
    }
    return 0;
}
