/* RAC5 role
 * Symbol: func_16ECE0
 * Name: ChooseCreatureState
 * Kind: inferred
 * Subsystem: Multiplayer / Creature behavior
 * Confidence: medium
 * Behavior: Chooses the next state number of a multiplayer creature. It
 *   drops a target that is no longer valid, looks for a new one when there is
 *   none, and returns 3 without a target. With a target it asks func_02EB80
 *   about the path to it and returns 8, 9, 10 or 11 from the state and the
 *   squared distance in the XZ plane, or 14 or 15 when the answer is not zero.
 *   The search prefers the nearest active object of the class list in
 *   D_001B1894 within 10 units, then keeps the current target, then takes the
 *   player that func_111F10 finds, within 25 units.
 * Evidence: func_076C28 is the point in volume test in the accepted
 *   LEVEL_17_0160E0, and the accepted LEVEL_17_111F10 finds the nearer of two
 *   candidates in the XZ plane. What each state number does is not known. The
 *   retail frame reserves 16 bytes that no instruction uses; an unused vector
 *   holds them.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16ECE0; one complete USA placement
 */

/* LEVEL_17.REL:0x16ECE0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;
typedef struct Volume Volume;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} Class;

typedef struct {
    char pad00[0x2C];
    Volume *volume;
    char *path;
} Config;

typedef struct {
    char *health;
    char pad04[0x4C];
    Object *target;
    unsigned char pathIndex;
} State;

struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Class *type;
    char pad44;
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[8];
    float delay;
    char pad74[0xC];
};

typedef struct {
    char pad000[0x30];
    Vec3 position;
    char pad03C[0x560];
    Object *object;
} Player;

typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x20];
    int count;
} Level;

extern Level *D_001B1894;

extern int func_037C08(char *health);
extern int func_076C28(Volume *volume, Vec3 *point);
extern Player *func_111F10(Vec3 *position, float *distance2);
extern int func_02EB80(Config *config, Object *object, Object *target, char *path, unsigned char index, void *unused, float a, float b);

static __inline__ int IsDecoy(Object *object)
{
    int result = 0;

    if (object != 0)
        result = object->type->id == 0xC9B607EE;
    return result;
}

static __inline__ void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Distance2XZ(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float Distance2(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ Object *FindDecoy(Object *self)
{
    float bestDistance = 100.0f;
    Object *object = D_001B1894->objects;
    Object *end = object + D_001B1894->count;
    Object *best = 0;

    for (; object != end; object++) {
        if ((object->flags & 1) && object->mode == 3) {
            float distance = Distance2XZ(&object->position, &self->position);

            if (distance < bestDistance) {
                bestDistance = distance;
                best = object;
            }
        }
    }
    return best;
}

static __inline__ void FindTarget(Object *object)
{
    State *state = object->state;
    Config *config = object->config;
    unsigned char decoy = IsDecoy(state->target);
    Object *found;
    Player *player;
    Vec3 offset; /* unused; the retail frame reserves these 16 bytes */
    Vec3 position;
    float distance;

    if (decoy) {
        if (state->target->mode != 3)
            state->target = 0;
        if (state->target != 0)
            return;
    }
    found = FindDecoy(object);
    if (found != 0) {
        state->target = found;
        return;
    }
    if (state->target != 0) {
        if (func_037C08(state->target->state->health))
            state->target = 0;
        else if (!func_076C28(config->volume, &state->target->position))
            state->target = 0;
        else if (Distance2(&object->position, &state->target->position) > 625.0f)
            state->target = 0;
        if (state->target != 0)
            return;
    }
    player = func_111F10(&object->position, &distance);
    if (player != 0) {
        Copy(&position, &player->position);
        if (func_076C28(config->volume, &position) && distance <= 625.0f)
            state->target = player->object;
    }
}

int func_16ECE0(Object *object)
{
    State *state = object->state;
    Config *config = object->config;
    unsigned char decoy = IsDecoy(state->target);
    int result;

    if (decoy) {
        if (state->target->mode != 3 || !(state->target->flags & 1))
            state->target = 0;
    }
    if (!decoy && state->target != 0) {
        if (func_037C08(state->target->state->health))
            state->target = 0;
        else if (!func_076C28(config->volume, &state->target->position))
            state->target = 0;
    }
    if (state->target == 0)
        FindTarget(object);
    if (state->target == 0)
        return 3;
    result = func_02EB80(config, object, state->target, config->path, state->pathIndex, 0, 0.9f, 1.85f);
    if (result == 0) {
        float dx = object->position.x - state->target->position.x;
        float dz = object->position.z - state->target->position.z;
        float distance = dx * dx + dz * dz;

        if (object->mode == 9) {
            if (distance <= 36.0f)
                return 0xA;
            return 9;
        }
        if (distance >= 64.0f)
            return 8;
        return 0xB;
    }
    if (result == 2)
        return object->delay <= 0.0f ? 0xE : 0xF;
    return 0xF;
}
