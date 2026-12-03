/* Apply the proximity fade to the first eligible player. */
struct FadeObject;
struct FadeTarget;
struct Obj;

extern unsigned char D_001E4410[];
extern int func_16FB78(struct FadeObject *actor, struct FadeTarget *player);
extern void func_1701A0(struct Obj *actor, void *player);
extern void *func_111AA0(int index);

int func_170890(void *actor)
{
    void *player = D_001E4410;
    unsigned int i;

    if (func_16FB78(actor, player)) {
found:
        func_1701A0(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_111AA0(i);
        if (player != 0 && func_16FB78(actor, player))
            goto found;
    }
    return 0;
}
