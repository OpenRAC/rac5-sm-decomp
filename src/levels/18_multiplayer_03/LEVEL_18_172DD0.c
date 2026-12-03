/* Apply the link action to the first nearby player with a pending slot. */
struct Obj;

extern unsigned char D_001E4410[];
extern int func_172CD8(struct Obj *actor, struct Obj *player);
extern void func_172930(char *actor, char *player);
extern void *func_111AA0(int index);

int func_172DD0(void *actor)
{
    void *player = D_001E4410;
    unsigned int i;

    if (func_172CD8(actor, player)) {
found:
        func_172930(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_111AA0(i);
        if (player != 0 && func_172CD8(actor, player))
            goto found;
    }
    return 0;
}
