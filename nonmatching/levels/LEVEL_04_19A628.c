/* USA LEVEL_04.REL:0x19A628. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 400/412 bytes, 100 differing words, first at
 * +0x0 at each of 2 isolated placements. Recover the fixed-up group offset
 * helper and the two sequential list update forms.
 */
typedef struct {
    char pad00[0x24];
    unsigned int type;
} Model;

typedef struct {
    char pad00[0x47];
    unsigned char count;
} ListInfo;

typedef struct Obj {
    char pad00[0x40];
    Model *model;
    char pad44[0x10];
    struct Obj **members;
    ListInfo *list;
    char pad5C[8];
    unsigned int flags;
} Obj;

typedef struct {
    int first[4], second[4];
    int group_offset;
    char pad24[0xC];
    int other_offset;
} Params;

typedef struct {
    char pad00[0x40];
    Obj *selected[8];
    unsigned char count, state, first_count, second_count;
} Work;

typedef struct {
    char pad00[0x54];
    Params *params;
    Work *work;
} Owner;

extern int D_002201B4;
extern unsigned int func_014810(int *offsets, unsigned int n);

int func_19A628(Owner *obj)
{
    Params *params = obj->params;
    Work *work = obj->work;
    Obj *group;
    unsigned int i;
    unsigned int member_count;

    if (params->group_offset == 0)
        return 0;
    group = (Obj *)(D_002201B4 + params->group_offset);
    if (group->model == 0) {
        params->group_offset = 0;
        return 0;
    }
    params->group_offset = (int)group;
    work->state = 0;
    work->first_count = func_014810(params->first, 4);
    work->second_count = func_014810(params->second, 4);
    for (i = 0; i < work->first_count; i++) {
        Obj *entry = (Obj *)params->first[i];
        entry->flags |= 0x20;
    }
    for (i = 0; i < work->second_count; i++) {
        Obj *entry = (Obj *)params->second[i];
        entry->flags |= 0x20;
    }
    work->count = 0;
    group = (Obj *)params->group_offset;
    member_count = group->list->count;
    for (i = 0; i < member_count; i++) {
        Obj *entry = group->members[i];
        if (entry->model->type == 0xD25FE964u)
            work->selected[work->count++] = entry;
    }
    if (params->other_offset != 0) {
        Obj *other = (Obj *)(D_002201B4 + params->other_offset);
        params->other_offset = (other->model != 0) ? (int)other : 0;
    }
    return 1;
}
