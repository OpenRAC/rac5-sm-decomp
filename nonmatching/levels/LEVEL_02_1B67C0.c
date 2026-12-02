/* Rykan V, pinned: 820/900 bytes, first difference +0x4.
 * Reconcile the proven 030820 integer result with its accepted void declaration, then review vector lifetimes and bounds insertion.
 */

typedef struct Object Object;
typedef struct GridNode GridNode;

typedef struct {
    char pad00[0x0C];
    unsigned int mask80;
    unsigned int mask100;
    unsigned int mask200;
    char pad18[0x1C];
} ModelPart;

typedef struct {
    char pad00[4];
    ModelPart *parts;
    char pad08[0x37];
    unsigned char flags;
} Model;

typedef struct {
    Object *object;
    char pad04[0x0C];
} Candidate;

typedef struct {
    char pad00[0x54];
    Candidate *candidates;
} CandidateSet;

typedef struct {
    char pad00[0x19];
    unsigned char nextMode;
    char pad1a[2];
} ScheduleEntry;

typedef struct {
    char pad00[0x58];
    ScheduleEntry *entries;
} Schedule;

typedef struct {
    char pad00[0x2C];
    void *volume;
    char pad30[0x1C];
    Schedule *schedule;
    char pad50[0x10];
    CandidateSet *set;
    char pad64[4];
    unsigned char scheduleIndex;
} State;

struct GridNode {
    GridNode *next;
    char pad04[0x0B];
    unsigned char pool;
    void *mesh;
    GridNode **link;
};

struct Object {
    char pad00[0x30];
    float position[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0x0E];
    State *state;
    GridNode *node;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern float D_002227C0;
extern float D_0023D938[];
extern char D_00246BF8[][0x68];
extern int func_08B060(void *volume, float *position);
extern int func_030820(float amount, char *out, char *actor, float *other, unsigned long flags);
extern int func_088610(void *lower, void *upper, void *mesh);
extern void func_09BC40(void *pool, void *node, float *lower, float *upper, unsigned int flags);
extern int func_083710(char *object);
extern void func_0835F8(void *object, unsigned int pose, float blend, int a, int b, float offset);
extern void func_1B5FC0(Object *object, unsigned char mode, int nextMode);

static inline void Unlink(GridNode *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

void func_1B67C0(Object *object)
{
    State *state = object->state;
    CandidateSet *set = state->set;
    int nextMode = 1;
    unsigned int i;
    float position[4];

    for (i = 0; i < 7; ++i) {
        Object *target = set->candidates[i].object;
        if (target != 0 && !(target->flags & 0x20)) {
            float x;
            float z;

            position[0] = target->position[0];
            position[1] = target->position[1];
            position[2] = target->position[2];
            position[3] = target->position[3];
            if (func_08B060(state->volume, position)) {
                x = object->position[0] - position[0];
                z = object->position[2] - position[2];
                if (x * x + z * z <= 625.0f) {
                    nextMode = 4;
                    break;
                }
            }
        }
    }

    if (nextMode == 1 && !(object->timer <= 0.0f)) {
        if (state->schedule->entries[state->scheduleIndex].nextMode == 1) {
            nextMode = 3;
        } else {
            float lower[4];
            float upper[4];
            int result = func_030820(D_002227C0, (char *)state, (char *)object, D_0023D938, 0);
            GridNode *node = object->node;
            Model *model = object->model;
            ModelPart *part = &model->parts[object->part];
            unsigned int flags = (object->flags & 0x1420) | 0x11;

            if (part->mask80)
                flags |= 0x80;
            if (part->mask100)
                flags |= 0x100;
            if (part->mask200)
                flags |= 0x200;
            if (model->flags == 1)
                flags |= 0x800;
            if (object->flags & 8)
                flags |= 0x400;

            if (func_088610(lower, upper, node->mesh)) {
                unsigned int pool = upper[0] - lower[0] > 8.0f || upper[2] - lower[2] > 8.0f;
                Unlink(node);
                node->pool = pool;
                func_09BC40(D_00246BF8[pool], node, lower, upper, flags);
            } else {
                Unlink(node);
            }
            if (result == 1) {
                if (func_083710((char *)object) != 11)
                    func_0835F8(object, 11, 0.15f, 0, 1, 0.0f);
                return;
            }
        }
    }
    func_1B5FC0(object, object->mode, nextMode);
}
