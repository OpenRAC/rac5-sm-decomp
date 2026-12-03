/* Apply the link action to the first nearby player with a pending slot. */
struct Obj;

extern unsigned char D_001E4090[];
extern int func_16DFE0(struct Obj *actor, struct Obj *player);
extern void func_16DC38(char *actor, char *player);
extern void *func_112CE8(int index);

int func_16E0D8(void *actor)
{
    void *player = D_001E4090;
    unsigned int i;

    if (func_16DFE0(actor, player)) {
found:
        func_16DC38(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112CE8(i);
        if (player != 0 && func_16DFE0(actor, player))
            goto found;
    }
    return 0;
}
