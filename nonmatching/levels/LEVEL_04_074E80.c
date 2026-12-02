/* USA LEVEL_04:0x074E80. Builds the paired particles for one chain segment. */
typedef struct Chain Chain;
typedef struct Definition Definition;
typedef struct Node Node;
typedef struct Child Child;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short id;
    unsigned short reserved;
} EffectId;

struct Definition {
    int first_kind;
    int second_kind;
    float first_scale;
    float second_scale;
    char pad10[0x28];
    unsigned int child_count;
    char pad3C[0x0C];
    int *choices;
    int choice_count;
};

struct Child {
    char pad00[0x3C];
    Child *next;
};

typedef struct {
    const Vec3 *from;
    Node *partner;
    float interpolation;
    const void *direction;
    Child *first_child;
    Child *last_child;
    Node *next;
    const void *base;
} ChainLink;

struct Node {
    void (*update)(void);
    char pad04[3];
    unsigned char length;
    int kind;
    Vec3 start;
    float start_scale;
    int end_kind;
    Vec3 end;
    float end_scale;
    ChainLink link;
};

extern EffectId D_002B25C0[];
extern Node *D_0020F858;
extern int rand(void);
extern float sqrtf(float);
extern void *func_096CC0(int, int, unsigned int, int, int);
extern void *func_096BA8(int, int, unsigned int, int, int);
extern void func_0755A8(Chain *, Definition *, Node *);
extern void func_09A948(int *);
extern Child *func_075198(Chain *, Definition *, Node *);

static inline void copy_vector(Vec3 *dest, const Vec3 *source)
{
    dest->x = source->x;
    dest->y = source->y;
    dest->z = source->z;
}

Node *func_074E80(Chain *chain, Definition *def, const Vec3 *from,
                  const void *direction, float interpolation, const void *base)
{
    int choice;
    int choices;
    Node *first;
    Node *second;
    float x, y, z;
    unsigned char length;
    unsigned int i;
    Node *previous;
    ChainLink *link;

    choices = def->choice_count;
    choice = choices != 0 ? rand() % choices : 0;
    first = func_096CC0(0, 1, D_002B25C0[def->choices[choice]].id, 1, 1);
    if (!first)
        return 0;

    link = &first->link;
    first->start_scale = first->end_scale = def->first_scale;
    first->update = 0;
    first->kind = first->end_kind = def->first_kind;
    copy_vector(&first->start, from);
    link->from = from;
    link->base = base;
    link->interpolation = interpolation;
    link->direction = direction;
    link->next = 0;
    link->last_child = 0;
    link->first_child = 0;
    func_0755A8(chain, def, first);

    choices = def->choice_count;
    choice = choices != 0 ? rand() % choices : 0;
    second = func_096BA8(0, 1, D_002B25C0[def->choices[choice]].id, 1, 1);
    if (!second) {
        if (first) {
            if (first == D_0020F858)
                D_0020F858 = 0;
            else
                func_09A948((int *)first);
        }
        return second;
    }

    second->start_scale = second->end_scale = def->second_scale;
    second->update = 0;
    second->kind = second->end_kind = def->second_kind;
    copy_vector(&second->start, from);
    copy_vector(&second->end, &first->end);
    x = first->end.x - first->start.x;
    y = first->end.y - first->start.y;
    z = first->end.z - first->start.z;
    length = (unsigned char)(int)(sqrtf(x * x + y * y + z * z) * 5.0f);
    first->length = length;
    second->length = length;
    second->link.partner = 0;
    link->partner = second;

    previous = first;
    for (i = 0; i < def->child_count; i++) {
        Child *child = func_075198(chain, def, previous);
        if (i == 0)
            link->first_child = child;
        if (link->last_child)
            link->last_child->next = child;
        link->last_child = child;
        previous = (Node *)child;
    }
    return first;
}

/*
 * USA REL trial under GNU EE divpad with -mno-check-zero-division.
 * Links 784 of 792 bytes. With independent addresses for the callee and data
 * roles, 151 words differ in each of levels 04, 08 and 24. First differing
 * word is +0x5C, in the destination of the signed remainder.
 * Reopen with the original choice-index lifetime and square-root schedule,
 * then recheck the five-argument allocator declarations against the callers.
 */
