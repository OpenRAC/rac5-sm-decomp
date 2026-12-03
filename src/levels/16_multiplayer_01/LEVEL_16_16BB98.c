/* Apply the proximity fade to the first eligible player. */
struct FadeObject;
struct FadeTarget;
struct Obj;

extern unsigned char D_001E4090[];
extern int func_16AE80(struct FadeObject *actor, struct FadeTarget *player);
extern void func_16B4A8(struct Obj *actor, void *player);
extern void *func_112CE8(int index);

int func_16BB98(void *actor)
{
    void *player = D_001E4090;
    unsigned int i;

    if (func_16AE80(actor, player)) {
found:
        func_16B4A8(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112CE8(i);
        if (player != 0 && func_16AE80(actor, player))
            goto found;
    }
    return 0;
}
