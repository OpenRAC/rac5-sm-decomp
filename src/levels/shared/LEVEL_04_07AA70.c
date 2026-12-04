/* USA LEVEL_04 0x07AA70, 76 bytes. The pinned GNU EE route reproduces
 * the Metalis, Dayni Moon and Treehouse placements with reviewed local bindings.
 * The default link first differs at +0x20 in Dayni Moon and Treehouse.
 * Reopen when the placement rows and typed producer declarations are integrated.
 * Retail reads the owner's flags before testing the effect pointer. */
typedef struct Owner {
    char pad00[0x64];
    unsigned int flags;
} Owner;

typedef struct Effect {
    char pad00[0x30];
    Owner *owner;
} Effect;

extern void *D_0020F858;
extern void func_09A948(int *address);

void func_07AA70(Effect *effect)
{
    if ((effect->owner->flags & 0x16) == 0) {
        return;
    }
    if (effect == 0) {
        return;
    }
    if (effect == D_0020F858) {
        D_0020F858 = 0;
        return;
    }
    func_09A948((int *)effect);
}
