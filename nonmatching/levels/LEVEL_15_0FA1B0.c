/* USA LEVEL_15.REL and LEVEL_21.REL at 0x0FA1B0.
 * Linked with pinned, 1204 of 1164 bytes.
 * 287 differing words by offset, first difference at +0x8.
 * Recover the original iteration variables and the lifetime of the selected
 * source group before retrying the initial loop schedule.
 */
struct SourceClass;
struct SourceInstance;
struct Child;

struct ChildRecord {
    char pad00[0x18];
};

struct ChildList {
    struct ChildRecord *records;
    int count;
};

struct OptionalChildren {
    char pad00[4];
    struct ChildList *list;
};

struct SourceClass {
    char pad00[4];
    int kind;
    char pad08[0xC];
    int *world_value;
    struct OptionalChildren *children;
    char pad1C[0x18];
};

struct SourceInstance {
    char pad00[0x40];
    void *active;
    unsigned char class_index;
    char pad45[0x1F];
    unsigned int flags;
    char pad68[0x18];
};

struct SourceGroup {
    char pad00[4];
    struct SourceClass *classes;
    char pad08[4];
    struct SourceInstance *instances;
    char pad10[0x14];
    unsigned int id;
    char pad28[8];
    int instance_count;
    char pad34[8];
    unsigned char class_count;
    char pad3D[7];
};

struct LevelData {
    char pad00[0x34];
    struct SourceGroup *groups;
    unsigned int group_count;
};

struct Class {
    char pad00[0xF4];
};

struct Child {
    char pad00[0x118];
};

struct Node {
    int flags;
    int kind;
    void (*link)(struct Node *);
    char pad0C[0x30];
    float lifetime;
    char pad40[0x2C];
    int seed;
    int index;
    struct Node *next;
};

struct World {
    char pad00[0x44098];
    struct Class *classes;
    int class_count;
    struct Node *nodes;
    int node_count;
    int finite_count;
};

struct Template {
    unsigned int words[6];
};

struct InstanceData {
    float data[20];
};

extern struct World D_002A8B58;
extern struct LevelData *D_0015B710;
extern char D_0016F570[];
extern char D_0016F590[];

extern void *memset(void *, int, unsigned int);
extern void func_029480(struct Template *, unsigned int, unsigned int, int);
extern void *func_0D4FE0(int, int, const char *, int);
extern void func_132430(int *);
extern void func_0F9B38(struct Class *, struct Template *, struct SourceClass *, int, int);
extern void func_11D540(struct Child *, struct Template *, int, int, struct ChildRecord *);
extern void func_0F9E38(struct Node *);
extern int rand(void);
extern void func_133E90(struct InstanceData *, struct SourceInstance *, int);
extern void func_0F9EA8(struct Node *, struct SourceInstance *, struct InstanceData *);

static __inline__ int IsActive(const struct SourceInstance *instance)
{
    return (instance->flags & 1) && instance->active != 0;
}

static __inline__ struct ChildList *GetChildList(const struct SourceClass *record)
{
    return record->children ? record->children->list : 0;
}

void func_0FA1B0(void)
{
    unsigned char used[128];
    struct Template defaults;
    struct InstanceData data;
    struct SourceGroup *group;
    struct SourceInstance *instances, *instance, *end;
    struct SourceClass *sources, *source;
    struct ChildList *list;
    struct ChildRecord *record;
    struct Class *classes, *output;
    struct Child *child;
    struct Node *node;
    unsigned int i, class_count;
    int used_count, child_count, count, index, kind, seed;

    D_002A8B58.class_count = 0;
    D_002A8B58.classes = 0;
    for (i = 0; i < D_0015B710->group_count; ++i)
        if (D_0015B710->groups[i].id == 0x35828482U)
            break;
    if (i == D_0015B710->group_count)
        return;

    group = &D_0015B710->groups[i];
    instances = group->instances;
    end = instances + group->instance_count;
    class_count = group->class_count;
    sources = group->classes;
    memset(used, 0, class_count);
    for (instance = instances; instance != end; ++instance)
        if (IsActive(instance))
            used[instance->class_index] = 1;

    used_count = 0;
    for (i = 0; i < class_count; ++i)
        used_count += used[i];
    if (!used_count)
        return;

    child_count = 0;
    for (i = 0; i < class_count; ++i) {
        if (used[i]) {
            list = GetChildList(&sources[i]);
            if (list)
                child_count += list->count;
        }
    }

    func_029480(&defaults, 0xFFFFFFFFU, 0xFFFFFFFFU, 1);
    classes = func_0D4FE0(used_count * sizeof(*classes), 0, D_0016F570, 0x266);
    child = func_0D4FE0(child_count * sizeof(*child), 0, D_0016F570, 0x267);
    output = classes;
    for (i = 0; i < class_count; ++i) {
        if (used[i]) {
            source = &sources[i];
            kind = source->kind;
            list = GetChildList(source);
            count = list ? list->count : 0;
            if (source->world_value)
                func_132430(source->world_value);
            func_0F9B38(output++, &defaults, source, (int)child, count);
            if (count) {
                record = source->children->list->records;
                index = 0;
                do {
                    func_11D540(child++, &defaults, (int)D_0016F590, kind, record++);
                } while (++index != count);
            }
        }
    }

    D_002A8B58.class_count = used_count;
    D_002A8B58.classes = classes;
    count = 0;
    for (instance = instances; instance != end; ++instance)
        count += IsActive(instance);
    D_002A8B58.node_count = count;
    node = func_0D4FE0(count * sizeof(*node), 0, D_0016F570, 0x297);
    D_002A8B58.nodes = node;

    index = 0;
    for (instance = instances; instance != end; ++instance) {
        if (IsActive(instance)) {
            node->flags = 0;
            node->kind = 5;
            node->link = func_0F9E38;
            seed = rand();
            node->next = 0;
            node->seed = seed;
            func_133E90(&data, instance, seed);
            func_0F9EA8(node, instance, &data);
            if (node->lifetime == 1.0e30f)
                node->index = -1;
            else
                node->index = index++;
            ++node;
        }
    }
    D_002A8B58.finite_count = index;
}
