/* USA LEVEL_09.REL:0x184810 (108 bytes), representative placement.
 * Pinned compiler, GNU EE assembler, default options.
 * Linked 108/108 bytes with 8 differing words,
 * first at +0xC. No matching credit.
 * Reopen with the ordering of the signed flag mask and the first dispatch.
 */

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x1E];
    int flags;
    char pad68[8];
    int value_70;
} Actor;

extern int D_002043F0;
extern void func_026550(int entry, int enabled, int immediate);

void func_184810(void *context)
{
    Actor *actor = context;
    int offset = (D_002043F0 - 1) * 2;

    actor->state = 2;
    actor->flags &= ~0x10;
    actor->value_70 = 0;
    func_026550(offset + 4, 1, 1);
    func_026550(offset + 0xA2, 1, 1);
}
