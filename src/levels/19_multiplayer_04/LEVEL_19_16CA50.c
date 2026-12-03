/* Apply the proximity fade to the first eligible player. */
struct FadeObject;
struct FadeTarget;
struct Obj;

extern unsigned char D_001E4210[];
extern int func_16BD38(struct FadeObject *actor, struct FadeTarget *player);
extern void func_16C360(struct Obj *actor, void *player);
extern void *func_113490(int index);

int func_16CA50(void *actor)
{
    void *player = D_001E4210;
    unsigned int i;

    if (func_16BD38(actor, player)) {
found:
        func_16C360(actor, player);
        return 1;
    }

    for (i = 1; i < 2; ++i) {
        player = func_113490(i);
        if (player != 0 && func_16BD38(actor, player))
            goto found;
    }
    return 0;
}
