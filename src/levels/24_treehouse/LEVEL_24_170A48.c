/* RAC5 role
 * Symbol: func_170A48
 * Name: CreateMiniTurretParts
 * Kind: inferred
 * Subsystem: Weapons / Mini turret
 * Confidence: medium
 * Behavior: Creates an object from the class with key 0x9FA3A84F at the
 *   given spot and returns it, or 0 when it cannot be created. The object is
 *   moved 0.7 along its forward direction, tied to the player of the owner,
 *   given the damage value of gadget 14 and a time of 1800, and hidden. A
 *   second object from another class becomes its child. Two of their
 *   directions are scaled to length 0.1, a random life between 12 and 25 is
 *   set, and the object is added to the owner's list.
 * Evidence: func_076C50 creates an object from a class entry found in
 *   D_001D7A10, func_022400 returns the slot of gadget 14, and func_173038
 *   appends the object to a list of the owner. LEVEL_24:0x1722B0 calls this
 *   function where the thrown ball hits the ground. That the object is the
 *   deployed turret is inferred from its callers.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x170A48; one complete USA placement
 */

/* LEVEL_24.REL:0x170A48 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Class;

typedef struct {
    char pad00[0x34];
    Class *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad00[0xF8];
    int index;
} Player;

typedef struct {
    char pad00[0x3C];
    int damage;
} Slot;

typedef struct {
    Player *player;
    int w04;
    Object *owner;
    Object *child;
    float f10;
    float scale;
    int damage;
    int w1C;
    char pad20[0xC];
    float life;
} State;

typedef struct {
    Player *player;
} OwnerState;

struct Object {
    char pad00[0x10];
    Vec3 forward;
    char pad1C[4];
    Vec3 up;
    char pad2C[4];
    Vec3 position;
    char pad3C[9];
    unsigned char state;
    unsigned char substate;
    char pad47[0x11];
    void *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

extern ClassTable *D_001D7A10[1];

extern float sqrtf(float value);
extern int rand(void);
extern Object *func_076C50(Class *entry, unsigned int key, void *spot, int a);
extern Slot *func_022400(int slot, int index);
extern void func_171938(Object *object);
extern void func_173038(Object *owner, Object *object);

static __inline__ Class *FindClass(ClassTable *table, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        Class *entry = &table->classes[i];

        if (entry->key == key) {
            return entry;
        }
    }
    return 0;
}

static __inline__ Object *Create(unsigned int class_key, unsigned int key, void *spot)
{
    Class *entry = FindClass(D_001D7A10[0], class_key);

    if (entry == 0) {
        return 0;
    }
    return func_076C50(entry, key, spot, 0xFF);
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void SetLength(Vec3 *v, float wanted)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length < 2.3841858e-07f) {
        return;
    }
    length = sqrtf(length);
    wanted = wanted / length;
    v->x *= wanted;
    v->y *= wanted;
    v->z *= wanted;
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

Object *func_170A48(Object *owner, void *spot)
{
    Object *object = Create(0x9FA3A84F, 0x9FA3A84F, spot);
    State *state;

    if (object == 0) {
        return 0;
    }
    AddScaled(&object->position, &object->forward, 0.7f);
    state = object->data;
    state->player = ((OwnerState *)owner->data)->player;
    state->damage = func_022400(14, state->player->index)->damage;
    object->substate = 1;
    object->timer = 1800.0f;
    object->state = 0;
    object->flags |= 0x20;
    state->child = Create(0x69657FF4, 0x07A73699, spot);
    state->scale = 0.1f;
    SetLength(&object->up, 0.1f);
    SetLength(&state->child->forward, state->scale);
    state->owner = owner;
    state->w04 = 0;
    state->f10 = 10.0f;
    state->w1C = 10;
    state->life = RandomRange(12.0f, 13.0f);
    func_171938(object);
    func_173038(owner, object);
    return object;
}
