/* Apply the link action to the first nearby player with a pending slot. */
struct Obj;

extern unsigned char D_001E4210[];
extern int func_16EE98(struct Obj *actor, struct Obj *player);
extern void func_16EAF0(char *actor, char *player);
extern void *func_113490(int index);

int func_16EF90(void *actor)
{
    void *player = D_001E4210;
    unsigned int i;

    if (func_16EE98(actor, player)) {
found:
        func_16EAF0(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_113490(i);
        if (player != 0 && func_16EE98(actor, player))
            goto found;
    }
    return 0;
}
