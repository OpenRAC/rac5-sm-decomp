/* USA LEVEL_01.REL:0x02B5A8, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 376/404 bytes, 91 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/20 placements.
 * Reopen: Recover the packed render-entry flag update and record cursor lifetimes. Verify data-region ownership and bind the local helper and data per module.
 * No matching credit.
 */
typedef struct {
    unsigned char pad00[8];
    int ignoredBit;
    unsigned char pad0c[4];
} BreakableSpec;

typedef struct {
    unsigned char pad00[0x40];
    void *callbackData;
    unsigned char pad44;
    unsigned char started;
    unsigned char pad46[2];
} BreakableState;

typedef struct {
    unsigned char pad00[0x54];
    unsigned short index;
    unsigned char kind;
    unsigned char bank;
    BreakableState *state;
    unsigned char pad5c[5];
    unsigned char flags;
    unsigned char extraCount;
    unsigned char ignoredMask;
} Breakable;

typedef struct {
    unsigned char pad00[0x10];
    Breakable *first;
    int count;
} BreakableGroup;

typedef struct {
    unsigned char pad00[0x24];
    BreakableGroup *groups;
} LevelGeometry;

typedef struct {
    BreakableSpec *specs;
    int count;
    unsigned char groupIndices[0x100];
    BreakableState *states;
} BreakableSetup;

typedef struct {
    unsigned char pad00[8];
    unsigned short flags;
    unsigned char pad0a[6];
} RenderEntry;

typedef struct {
    RenderEntry *entries;
    unsigned char pad04[0x64];
} RenderBank;

extern LevelGeometry *D_00206D90;
extern BreakableSetup D_00231770;
extern unsigned char D_001F44B0[];
extern RenderBank D_0022F75C[];
extern int D_00231884;
extern unsigned char D_0023188C[];
extern void func_036680(void *);

void func_02B5A8(void)
{
    BreakableGroup *groups = D_00206D90->groups;
    BreakableState *state = D_00231770.states;
    int i;

    for (i = 0; i < D_00231770.count; ++i) {
        BreakableGroup *group = &groups[D_00231770.groupIndices[i]];
        Breakable *item = group->first;
        int remaining = group->count;
        int ignore = D_00231770.specs[i].ignoredBit;

        for (; remaining > 0; --remaining) {
            unsigned short index;
            unsigned short flags;

            state->callbackData = D_001F44B0;
            state->started = 0;
            if (ignore >= 0)
                item->ignoredMask = ~(1U << (ignore & 31));
            index = item->index;
            item->kind = 2;
            item->state = state++;
            flags = 0x701 | (((~item->flags) & 1) << 5);
            if (index != 0xffff)
                D_0022F75C[item->bank].entries[index].flags = flags;

            item = (Breakable *)((unsigned char *)item + sizeof(*item)
                                 + item->extraCount * 8);
        }
    }

    func_036680(D_0023188C);
    D_00231884 = 0;
}
