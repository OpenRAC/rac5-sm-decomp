/* RAC5 role
 * Symbol: func_1F98F0
 * Name: VehicleController_Update
 * Kind: descriptive
 * Subsystem: Metalis / Vehicles
 * Confidence: high
 * Behavior: Update callback for a controller of up to eight vehicles. It
 *   removes the vehicles whose bit is set in the leaving mask by moving the
 *   last slot into the gap, then updates each remaining vehicle and records
 *   its previous and new horizontal position, unit step, speed and radius. It
 *   runs the callbacks of up to sixteen linked objects and the two other lists
 *   of the configuration on these records, separates overlapping vehicles,
 *   processes the leading one and keeps a copy of the first 64 bytes of its
 *   object.
 * Evidence: Class callback VehicleController::update. func_1FC1F0 separates
 *   overlapping circles from these records, func_1FC3A8 returns the radius,
 *   func_1AE210 releases the objects tied to a slot, and func_1FBB48 processes
 *   the slots with the same records. The names trigger, spawner and hazard of
 *   the three lists are not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F98F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1F98F0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct Object Object;

typedef struct {
    float m[16];
} ObjectHeader;

typedef struct {
    Vec2 previous;
    Vec2 step;
    float speed;
    float radius;
} Step;

typedef struct {
    void (*update)(Object *object, Object *controller, Step *steps);
} Callbacks;

typedef struct {
    char pad00[0x1C];
    void (*update)(Object *object, float time);
} Class;

typedef struct {
    Object *object;
    int value;
} Slot;

typedef struct {
    Slot slots[8];
    Slot *leader;
    unsigned char count;
    unsigned char leaving;
    unsigned char active;
    unsigned char triggerCount;
    unsigned char spawnerCount;
    unsigned char hazardCount;
} State;

typedef struct {
    Object *triggers[16];
    Object *spawners[4];
    Object *hazards[4];
} Config;

struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Class *type;
    char pad44[0x10];
    Config *config;
    void *state;
    char pad5C[8];
    int flags;
};

extern Vec3 D_00261AF8;
extern unsigned char D_00237F8E;
extern ObjectHeader D_0027EE78;

extern float sqrtf(float x);
extern void func_0C1F88(int value);
extern void func_0C20C8(int value);
extern void func_17C5A0(Object *spawner, Object *controller, Step *steps);
extern void func_17CAD0(Object *hazard, Object *controller, Step *steps);
extern void func_1AE210(Slot *slot);
extern void func_1FBB48(Object *controller, Step *steps);
extern void func_1FBC98(Object *object);
extern void func_1FC1F0(Object *controller, Step *steps);
extern float func_1FC3A8(Object *object);

static __inline__ void CopyXZ(Vec2 *out, Vec3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ void SubXZ(Vec2 *out, Vec3 *a, Vec2 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float Normalize(Vec2 *v, Vec3 *fallback)
{
    float length2 = v->x * v->x + v->z * v->z;
    float length;
    float by;

    if (length2 < 2.3841858e-07f) {
        v->x = fallback->x;
        v->z = fallback->z;
        return 0.0f;
    }
    length = sqrtf(length2);
    by = 1.0f / length;
    v->x = by * v->x;
    v->z = by * v->z;
    return length;
}

static __inline__ void CopySlot(Slot *out, Slot *in)
{
    *out = *in;
}

static __inline__ void RemoveSlot(State *state, unsigned char index, unsigned char bit)
{
    Slot *slot = &state->slots[index];
    int leaving;

    state->count--;
    func_1AE210(slot);
    CopySlot(slot, &state->slots[state->count]);
    if (&state->slots[state->count] == state->leader)
        state->leader = slot;
    leaving = state->leaving & ~bit;
    leaving |= (unsigned char)((leaving & (1 << state->count)) >> state->count) << index;
    state->leaving = leaving;
}

void func_1F98F0(Object *controller, float time)
{
    State *state = controller->state;
    Config *config = controller->config;
    Step steps[8];
    unsigned char slot;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int n;

    if (!state->active)
        return;
    func_0C1F88(1);
    func_0C20C8(1);
    for (slot = 0; slot < state->count; slot++) {
        unsigned char bit = 1 << slot;

        if (state->leaving & bit) {
            RemoveSlot(state, slot, bit);
            slot--;
        }
    }
    state->leaving = 0;
    for (j = 0; j < state->count; j++) {
        Object *object = state->slots[j].object;

        steps[j].radius = func_1FC3A8(object);
        CopyXZ(&steps[j].previous, &object->position);
        if (!(object->flags & 6))
            object->type->update(object, time);
        SubXZ(&steps[j].step, &object->position, &steps[j].previous);
        steps[j].speed = Normalize(&steps[j].step, &D_00261AF8);
    }
    for (i = 0; i < state->triggerCount; i++) {
        Object *trigger = config->triggers[i];
        void (*update)(Object *object, Object *controller, Step *steps) = (*(Callbacks **)trigger->state)->update;

        if (update != 0)
            update(trigger, controller, steps);
    }
    for (k = 0; k < state->spawnerCount; k++)
        func_17C5A0(config->spawners[k], controller, steps);
    for (n = 0; n < state->hazardCount; n++)
        func_17CAD0(config->hazards[n], controller, steps);
    func_1FC1F0(controller, steps);
    if (state->leader != 0)
        func_1FBC98(state->leader->object);
    func_1FBB48(controller, steps);
    if (state->leader != 0) {
        ObjectHeader *header = (ObjectHeader *)state->leader->object;

        D_00237F8E = 1;
        D_0027EE78 = *header;
    }
}
