/* RAC5 role
 * Symbol: func_131570
 * Name: UpdateBiteAttack
 * Kind: descriptive
 * Subsystem: Enemies / Melee state
 * Confidence: medium
 * Behavior: Forgets a target whose flags 0x40E are set. While the bite is
 *   not yet used it turns the aim to the target and, in the first half of the
 *   animation, tests once whether the target is within 2 units and inside the
 *   front cone, then hits it with attack 0x15 or 0x16 and reports the hit.
 *   When the animation ends it stops after three hits, repeats the bite if the
 *   target is still in range, or picks the next state. Last it recomputes the
 *   bone pose and moves the collision node to the pool for its size.
 * Evidence: func_076688 returns the animation progress and func_0766B0 tells
 *   its end, the handler in the model receives damage, element and hit class
 *   of D_00207BD8, func_133CF8 returns the range record of the actor, and the
 *   node is unlinked and passed to func_08E1C0 like in the registration code.
 *   That the attack is a bite is an assumption.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x131570; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x131570 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Actor Actor;

typedef struct {
    unsigned char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    unsigned char pad_18[0x1C];
} ModelEntry;

typedef struct {
    int field_00;
    ModelEntry *entries;
    unsigned char pad_08[0x18];
    int (*damage)(Actor *actor, float damage, int element, int hit_class, const Vec4 *point, const Vec4 *direction, Actor *source);
    unsigned char pad_24[0x1B];
    unsigned char mode;
} Model;

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct Node {
    struct Node *next;
    unsigned char pad_04[0xB];
    unsigned char pool;
    Actor *owner;
    struct Node **link;
} Node;

typedef struct {
    Node node;
    int field_18;
    float aim[20];
    Actor *target;
    int field_70;
    float *bone;
    unsigned char field_78[0x30];
    float pose[14];
    int field_E0;
    int field_E4;
    unsigned int node_flags;
    unsigned char hits;
} State;

typedef struct {
    float distance;
    float cosine;
    int field_08;
} Range;

struct Actor {
    unsigned char pad_00[0x20];
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char field_45;
    unsigned char bitten;
    unsigned char pad_47[0x11];
    State *state;
    unsigned char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    unsigned char pad_00[0x68];
} Pool;

extern char *D_001E34E4;
extern DamageInfo D_00207BD8[];
extern float D_0020A208[];
extern Pool D_0021C478[2];

extern float sqrtf(float x);
extern void func_1BA9E0(float *aim, Vec4 *out, const Vec4 *from, const Vec4 *to);
extern void func_1BADC0(float *aim, Actor *actor, Vec4 *heading, float *spring);
extern float func_076688(void *actor);
extern int func_022C68(unsigned int slot, int step);
extern int func_0153D0(void *events, int kind, Actor *target, int result);
extern int func_0766B0(void *actor, int mode);
extern void func_132758(char *actor);
extern int func_130A38(Actor *actor);
extern void func_130CA8(Actor *actor, int next, int mode);
extern Range *func_133CF8(Actor *actor, State *state);
extern void func_11E9C0(Actor *actor, float *pose, float *bone);
extern void func_11A210(void *out, void *bone);
extern int func_07B530(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_08E1C0(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, float s, const Vec4 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float DirectionTo(Vec4 *out, const Vec4 *to, const Vec4 *from, const Vec4 *fallback)
{
    float length_sq;
    float length;

    Sub(out, to, from);
    length_sq = Dot(out, out);
    if (length_sq < 2.3841857910156e-07f) {
        Copy(out, fallback);
        return 0.0f;
    }
    length = Sqrt(length_sq);
    Scale(out, 1.0f / length, out);
    return length;
}

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static inline int Damage(Actor *target, int index, const Vec4 *point, const Vec4 *direction, Actor *source)
{
    const DamageInfo *info;

    if (target->model->damage == 0)
        return -1;
    info = &D_00207BD8[index];
    return target->model->damage(target, DamageOf(info), info->element, info->hit_class, point, direction, source);
}

static inline int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option_0C == 0)
        flags = plain;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Unlink(Node *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

static inline void MoveToPool(Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int pool)
{
    Unlink(node);
    node->pool = pool;
    func_08E1C0(&D_0021C478[pool], node, low, high, flags);
}

static inline void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07B530(&low, &high, node->owner))
        MoveToPool(node, &low, &high, flags, IsLarge(&low, &high));
    else
        Unlink(node);
}

void func_131570(Actor *actor)
{
    State *state = actor->state;
    Vec4 heading;
    Vec4 direction;

    if (state->target != 0 && (state->target->flags & 0x40E))
        state->target = 0;
    if (state->target != 0 && actor->bitten == 0) {
        func_1BA9E0(state->aim, &heading, &actor->position, &state->target->position);
        func_1BADC0(state->aim, actor, &heading, D_0020A208);
        if (func_076688(actor) < 0.5f) {
            Actor *target = state->target;
            float distance;

            direction.w = 0.0f;
            distance = DirectionTo(&direction, &target->position, &actor->position, &actor->forward);
            actor->bitten = 1;
            if (distance <= 2.0f && Dot(&direction, &actor->forward) >= 0.7f) {
                int result;

                state->hits++;
                result = Damage(target, func_022C68(5, -1) ? 0x16 : 0x15, &actor->position, &direction, actor);
                func_0153D0(D_001E34E4, 5, target, result);
            }
        }
    }
    if (func_0766B0(actor, 1)) {
        float distance;
        Range *range;

        if (state->hits > 2) {
            func_132758((char *)actor);
            return;
        }
        if (state->target == 0) {
            func_130CA8(actor, (unsigned char)func_130A38(actor), 0);
            return;
        }
        distance = DirectionTo(&heading, &state->target->position, &actor->position, &actor->forward);
        range = func_133CF8(actor, state);
        if (distance <= range->distance && Dot(&heading, &actor->forward) > range->cosine)
            actor->bitten = 0;
        else
            func_130CA8(actor, (unsigned char)func_130A38(actor), 0);
    }
    if (state->bone != 0) {
        func_11E9C0(actor, state->pose, state->bone);
        func_11A210(state->field_78, state->bone);
        UpdateNode(&state->node, NodeFlags(actor) | state->node_flags);
    }
}
