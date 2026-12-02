/* USA LEVEL_18.REL:0x170890.
 * Pinned -O2 -G0 SN link: 148/148 bytes, 15 differing words. First byte
 * differs at +0x8.
 * The default and searched targets share the same action. Recover the
 * counter lifetime that materializes it after the first predicate. Review
 * accepted callers that omit the actor.
 */
struct Actor;
struct Target;

extern unsigned char D_001E4410[];
extern int func_16FB78(struct Actor *actor, struct Target *target);
extern void func_1701A0(struct Target *actor, struct Target *target);
extern struct Target *func_111AA0(unsigned int slot);

int func_170890(struct Actor *actor)
{
    struct Target *target = (struct Target *)D_001E4410;
    unsigned int slot = 1;

    if (func_16FB78(actor, target)) {
apply:
        func_1701A0((struct Target *)actor, target);
        return 1;
    }

    do {
        target = func_111AA0(slot);
        if (target && func_16FB78(actor, target))
            goto apply;
    } while (++slot < 2);

    return 0;
}
