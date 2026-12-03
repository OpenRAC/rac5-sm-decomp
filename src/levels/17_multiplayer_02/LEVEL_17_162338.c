/* Apply the proximity fade to the first eligible player. */
struct FadeObject;
struct FadeTarget;
struct Obj;

extern unsigned char D_001D5390[];
extern int func_161620(struct FadeObject *actor, struct FadeTarget *player);
extern void func_161C48(struct Obj *actor, void *player);
extern void *func_112478(int index);

int func_162338(void *actor)
{
    void *player = D_001D5390;
    unsigned int i;

    if (func_161620(actor, player)) {
found:
        func_161C48(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_112478(i);
        if (player != 0 && func_161620(actor, player))
            goto found;
    }
    return 0;
}
