/* Apply the link action to the first nearby player with a pending slot. */
struct Obj;

extern unsigned char D_001D5390[];
extern int func_164780(struct Obj *actor, struct Obj *player);
extern void func_1643D8(char *actor, char *player);
extern void *func_112478(int index);

int func_164878(void *actor)
{
    void *player = D_001D5390;
    unsigned int i;

    if (func_164780(actor, player)) {
found:
        func_1643D8(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112478(i);
        if (player != 0 && func_164780(actor, player))
            goto found;
    }
    return 0;
}
