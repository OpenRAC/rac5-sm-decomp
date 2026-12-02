/* USA LEVEL_18.REL:0x172DD0.
 * Pinned -O2 -G0 SN link: 148/148 bytes, 15 differing words. First byte
 * differs at +0x8.
 * The default and searched targets share the same action. Recover counter
 * lifetime and reconcile the accepted call sites.
 */
struct Actor;
struct Target;

extern unsigned char D_001E4410[];
extern int func_172CD8(struct Actor *actor, struct Target *target);
extern void func_172930(char *actor, char *target);
extern struct Target *func_111AA0(unsigned int slot);

int func_172DD0(struct Actor *actor)
{
    struct Target *target = (struct Target *)D_001E4410;
    unsigned int slot = 1;

    if (func_172CD8(actor, target)) {
apply:
        func_172930((char *)actor, (char *)target);
        return 1;
    }

    do {
        target = func_111AA0(slot);
        if (target && func_172CD8(actor, target))
            goto apply;
    } while (++slot < 2);

    return 0;
}
