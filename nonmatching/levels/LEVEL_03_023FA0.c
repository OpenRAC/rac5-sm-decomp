/* USA LEVEL_03.REL 0x023FA0. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 360/360 bytes, 22 differing words.
 * First differing word +0x34.
 * Standalone comparison covers 7 placements using the representative local bindings.
 * Reopen when evidence supports this next step.
 * Qualify the three local callee and two data bindings, then recover the lookup entry count and transition guard schedule.
 */
/* Releases active objects from the two designated lists during the transition. */
struct O07C670 {
    char pad00[0x64];
    unsigned int flags;
    char pad68[0x18];
};

typedef struct {
    char pad00[0xC];
    struct O07C670 *objects;
    char pad10[0x14];
    unsigned int key;
    char pad28[8];
    unsigned int count;
    char pad34[0x10];
} List;

typedef struct {
    char pad00[0x34];
    List *lists;
    unsigned int count;
} Level;

typedef struct {
    char pad00[0x5D4];
    int pending;
} Transition;

extern Level *D_0021F410;
extern Transition *D_0020CC64;
extern void func_1376F0(void);
extern void func_07C468(struct O07C670 *object, int notify);
extern void func_03A428(char *object);

static __inline__ List *find_list(Level *level, unsigned int key)
{
    unsigned int i;
    List *list = level->lists;
    for (i = 0; i < level->count; i++, list++) {
        if (list->key == key)
            return list;
    }
    return 0;
}

static __inline__ void release_list(List *list)
{
    struct O07C670 *object = list->objects;
    unsigned int i;

    for (i = 0; i < list->count; i++, object++) {
        if (object->flags & 1)
            func_07C468(object, 1);
    }
}

void func_023FA0(void)
{
    func_1376F0();
    release_list(find_list(D_0021F410, 0xA6FC50BBu));
    if (D_0020CC64->pending != 0)
        func_03A428((char *)D_0020CC64);
    release_list(find_list(D_0021F410, 0x227D4A51u));
}
