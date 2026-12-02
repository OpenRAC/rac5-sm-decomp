/* Update the selected draw entry for each flagged CrabMP group record. */
typedef struct RenderObject RenderObject;

typedef struct {
    unsigned char unknown[0x30];
    RenderObject *model;
} ModelLink;

typedef struct {
    unsigned char unknown[0x70];
    unsigned char model_index;
} ModelSelection;

typedef struct {
    unsigned char unknown_00[0x54];
    ModelLink *link;
    ModelSelection *selection;
    unsigned char unknown_5C[8];
    unsigned int flags;
    unsigned char unknown_68[0x18];
} ModelEntry;

typedef struct {
    unsigned char unknown_00[0x0C];
    ModelEntry *entries;
    unsigned char unknown_10[0x20];
    int entry_count;
} ModelGroup;

extern void func_14B018(RenderObject *model, int index);

void func_139C00(ModelGroup *group)
{
    ModelEntry *entry = group->entries;
    ModelEntry *end = entry + group->entry_count;

    for (; entry != end; ++entry) {
        if (entry->flags & 1)
            func_14B018(entry->link->model, entry->selection->model_index);
    }
}
