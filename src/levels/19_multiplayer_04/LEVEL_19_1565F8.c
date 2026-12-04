/* Update the selected draw entry for each flagged MonsterRamMP group record. */
typedef struct RenderObject RenderObject;

typedef struct {
    char pad00[0x30];
    RenderObject *object;
} ControllerLink;

typedef struct {
    char pad00[0x50];
    unsigned char index;
} ControllerState;

typedef struct {
    char pad00[0x54];
    ControllerLink *link;
    ControllerState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
} GroupEntry;

typedef struct {
    char pad00[0xC];
    GroupEntry *entries;
    char pad10[0x20];
    int count;
} Group;

extern void func_145380(RenderObject *object, int index);

void func_1565F8(Group *group)
{
    GroupEntry *entry = group->entries;
    GroupEntry *end = entry + group->count;

    for (; entry != end; ++entry) {
        if (entry->flags & 1)
            func_145380(entry->link->object, entry->state->index);
    }
}
