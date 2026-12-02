/* USA LEVEL_01.REL at 0x0974A8, 88 bytes.
 * Adapted from the accepted boot PAR_CreateGroup implementation with the
 * level's two table symbols.
 * Pinned GCC with -mno-check-zero-division and gnu-ee-trial links the
 * representative exactly. The same object reproduces all 20 reviewed sites
 * in isolated links with their respective packed table addresses. Default
 * address-symbol resolution first differs at word +0x0C or +0x10 elsewhere.
 * Reopen with accepted placement controls for the numerator table and
 * reconciliation of the second argument's width in the level callers.
 * No matching credit.
 */

typedef struct PAR_Group {
    struct PAR_Group *list[4];
    short block_index;
    unsigned char mode;
    unsigned char last_index;
} PAR_Group;

typedef struct {
    unsigned char pad[8];
    unsigned short size;
    unsigned char pad2[0x1E];
} tParBlock;

extern tParBlock D_002982CC[];
extern const int D_002108E0[];

void func_0974A8(PAR_Group *group, int block_index, int mode)
{
    tParBlock *block = &D_002982CC[block_index];

    group->block_index = block_index;
    group->list[0] = group;
    group->list[1] = group;
    group->list[2] = group;
    group->list[3] = group;
    group->mode = mode;
    group->last_index = D_002108E0[mode] / block->size - 1;
}
