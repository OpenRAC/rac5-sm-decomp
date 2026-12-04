/* USA LEVEL_02.REL:0x1AB370, 848-byte body.
 * pinned and SN link give 832 bytes and 203
 * differing words from +0x4.
 * The frame step is capped at two, as in the spring integrator.
 * Recover the table's producer and the signed countdown's live range
 * before revisiting the state dispatch and the final bounds relink.
 */
typedef struct Actor Actor;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float volume;
    float scale_18;
    float scale_1c;
    float scale_20;
} SoundSettings;

typedef struct {
    Actor *trigger;
    float travel;
    float offset;
    float velocity;
    SoundSettings *sound;
    Voice *voice;
} MoveState;

typedef struct {
    char pad00[0xc];
    int flag_0c;
    int flag_10;
    int flag_14;
    char pad18[0x1c];
} ActorVariant;

typedef struct {
    char pad00[4];
    ActorVariant *variants;
    char pad08[0x37];
    unsigned char effect_class;
} ActorClass;

typedef struct BoundsNode {
    struct BoundsNode *next;
    char pad04[0xb];
    unsigned char region;
    Actor *source;
    struct BoundsNode **back;
} BoundsNode;

struct Actor {
    char pad00[0x30];
    float position[4];
    ActorClass *kind;
    unsigned char variant;
    unsigned char state;
    unsigned char movement_profile;
    char pad47[0xd];
    MoveState *move;
    BoundsNode *node;
    int event_key;
    char pad60[4];
    unsigned int flags;
};

typedef struct {
    char pad00[4];
    float target_offset;
    float limit;
    float stiffness;
    float damping;
    float max_step;
} MovementProfile;

typedef struct {
    char bytes[0x68];
} BoundsRegion;

extern float D_00203F1C;
extern MovementProfile D_0023C308[];
extern BoundsRegion D_00246BF8[];

extern void func_0872A0(Actor *, int sound, Voice **, int loop,
                       int c4, int b1, unsigned char priority, int b0,
                       float f0, float f1, float f2, float f3);
extern void func_028E70(int key);
extern void func_087408(char *voice);
extern void func_082F58(Actor *, int notify);
extern int func_088610(void *, void *, void *);
extern void func_09BC40(BoundsRegion *, BoundsNode *, float *, float *, unsigned int);

static __inline__ void unlink_node(BoundsNode *node)
{
    if (node->back != 0) {
        *node->back = node->next;
        if (node->next != 0)
            node->next->back = node->back;
        node->back = 0;
    }
}

void func_1AB370(Actor *actor)
{
    MoveState *move = actor->move;
    BoundsNode *node = actor->node;
    SoundSettings *sound;
    MovementProfile *profile;
    ActorVariant *variant;
    float limit;
    float max_step;
    float step;
    int frames;
    int maximum_steps = 2;
    const int *selected;
    int count;
    unsigned int flags;
    unsigned int base;
    int region;
    float lo[4];
    float hi[4];

    if (actor->state == 0) {
        if (move->trigger->flags & 6) {
            actor->state = 1;
            sound = move->sound;
            if (sound != 0) {
                func_0872A0(actor, (int)sound, &move->voice, 0, 0, 0, 0, 1,
                           sound->volume, sound->scale_18, sound->scale_1c, sound->scale_20);
            }
        }
        return;
    }
    if (actor->state != 1)
        return;

    frames = (int)(D_00203F1C * 59.998802185058594f);
    selected = &frames;
    if (frames >= 2)
        selected = &maximum_steps;
    count = *selected;
    profile = &D_0023C308[actor->movement_profile];
    max_step = profile->max_step;
    while (count > 0) {
        step = (profile->target_offset - move->offset) * profile->stiffness
            - move->velocity * profile->damping;
        move->velocity = step;
        if (max_step < step)
            move->velocity = max_step;
        else if (step < -max_step)
            move->velocity = -max_step;
        move->offset += move->velocity;
        --count;
    }

    move->travel += move->offset;
    limit = profile->limit;
    if ((0.0f < limit && limit <= move->travel) ||
        (limit < 0.0f && actor->position[1] <= limit)) {
        actor->state = 2;
        func_028E70(actor->event_key);
        func_087408((char *)move->voice);
        func_082F58(actor, 1);
        return;
    }

    actor->position[1] -= max_step;
    variant = &actor->kind->variants[actor->variant];
    base = actor->flags & 0x1420;
    flags = base | 1;
    if (variant->flag_0c != 0)
        flags = base | 0x81;
    if (variant->flag_10 != 0)
        flags |= 0x100;
    if (variant->flag_14 != 0)
        flags |= 0x200;
    if (actor->kind->effect_class == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_088610(lo, hi, node->source)) {
        float dx = hi[0] - lo[0];
        float dz = hi[2] - lo[2];

        region = dx > 8.0f || dz > 8.0f;
        unlink_node(node);
        node->region = region;
        func_09BC40(&D_00246BF8[region], node, lo, hi, flags);
    } else {
        unlink_node(node);
    }
}
