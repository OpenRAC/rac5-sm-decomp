/* USA LEVEL_18.REL:0x171520.
 * Pinned -O2 -G0 SN link: 148/148 bytes, 15 differing words. First byte
 * differs at +0x8.
 * The default and searched targets share the same action. Recover counter
 * lifetime and reconcile the accepted call sites.
 */

extern unsigned char D_001E4410[];
extern int func_171478(char *actor, char *target);
extern void func_171028(unsigned char *actor, unsigned char *target);
extern char *func_111AA0(unsigned int slot);

int func_171520(char *actor)
{
    char *target = (char *)D_001E4410;
    unsigned int slot = 1;

    if (func_171478(actor, target)) {
apply:
        func_171028((unsigned char *)actor, (unsigned char *)target);
        return 1;
    }

    do {
        target = func_111AA0(slot);
        if (target && func_171478(actor, target))
            goto apply;
    } while (++slot < 2);

    return 0;
}
