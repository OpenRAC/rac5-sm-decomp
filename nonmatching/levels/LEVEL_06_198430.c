/*
 * LEVEL_06.REL [0x198430, 0x1985DC).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 420 of 428 bytes with 103 differing words. First
 * difference +0x4.
 * Reopen on the two cleanup walks and pairwise clearing order. The corrected loop bound
 * reads the child count at work +0x158.
 */
typedef struct {
    unsigned char reserved_00[0x18];
    unsigned char flags;
    unsigned char reserved_19[3];
} Slot;

typedef struct {
    Slot slots[12];
    unsigned char reserved_150[8];
    unsigned char count;
} Slots;

typedef struct {
    unsigned char reserved_00[0x58];
    Slots *work;
    unsigned char reserved_5C[8];
    int flags;
} RelatedActor;

typedef struct {
    RelatedActor *slot_owner;
    unsigned char reserved_04[8];
    RelatedActor *linked_actor;
} Links;

typedef struct {
    unsigned short sound_index;
    unsigned char reserved_02;
    unsigned char pool_index;
    unsigned char reserved_04[12];
    void *effect_actor;
    unsigned char slot;
    unsigned char reserved_15[3];
    int *units[4];
    unsigned char reserved_28[8];
    char *first_sound;
    char *second_sound;
    unsigned char reserved_38;
    unsigned char sound_active;
} Work;

typedef struct {
    unsigned char reserved_00[0x54];
    Links *links;
    Work *work;
} Actor;

typedef struct {
    unsigned char storage[0x68];
} Pool;

extern Pool D_0021C478[];
extern int *D_001E5298;

extern void *memset(void *, int, unsigned int);
extern void func_08E4A8(Pool *, unsigned int);
extern void func_076268(void *, int);
extern void func_07A718(char *);
extern void func_090550(int *);
extern void func_017DD8(Actor *);

static __inline__ void release_unit(int **slot)
{
    if (*slot != 0) {
        if (*slot == D_001E5298)
            D_001E5298 = 0;
        else
            func_090550(*slot);
    }
    *slot = 0;
}

void func_198430(Actor *actor)
{
    Links *links = actor->links;
    Work *work = actor->work;
    Slots *slots;
    Slot *slot;
    int **second;

    if (links->slot_owner != 0) {
        slots = links->slot_owner->work;
        slot = &slots->slots[work->slot];
        if (slot->flags & 1)
            --slots->count;
        memset(slot, 0, sizeof(*slot));
    }

    if (work->sound_active) {
        Pool *pool = &D_0021C478[work->pool_index];
        if (work->sound_index != 0xFFFF)
            func_08E4A8(pool, work->sound_index);
        work->sound_index = 0xFFFF;
    }

    if (work->effect_actor != 0)
        func_076268(work->effect_actor, 1);
    if (work->first_sound != 0) {
        func_07A718(work->first_sound);
        work->first_sound = 0;
    }
    if (work->second_sound != 0) {
        func_07A718(work->second_sound);
        work->second_sound = 0;
    }

    if (links->linked_actor != 0)
        links->linked_actor->flags &= ~0x10;

    for (second = &work->units[2]; second < &work->units[4]; ++second) {
        release_unit(second - 2);
        release_unit(second);
    }
    func_017DD8(actor);
}
