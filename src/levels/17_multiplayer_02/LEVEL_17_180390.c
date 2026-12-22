/* RAC5 role
 * Symbol: func_180390
 * Name: SpawnMutantCow
 * Kind: descriptive
 * Subsystem: Weapons / Mutant cow
 * Confidence: medium
 * Behavior: Creates a mutant cow at a given place, or a mutant mad cow when
 *   the level parameter is 2 or more. The place is first made upright and
 *   orthonormal. If the class is not in the loaded table, one retry is made
 *   with level 1 when the last parameter allows it, and the result stays null.
 *   Otherwise the new object keeps the player of the source object, a ray is
 *   cast down from slightly above, the object is lowered to the hit point, and
 *   it is linked to the object it stands on when that one is flagged and has a
 *   unit matrix. The object then gets its first state and a timer; without a
 *   usable hit it goes to state 5 with timer 0.
 * Evidence: The class ids 0x9412C3E8 and 0x7C7A2E3F are MutantCow and
 *   MutantMadCow in the module class table, and D_001A7EA0 holds the loaded
 *   classes in records of 0x44 bytes. func_01E570 is the ray test, func_180FE0
 *   the state setter. The call to func_0221E8 with 13 and the player word at
 *   +0xF8 decides between state 3 with 150 and state 1 with 180; its meaning
 *   is not established here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x180390; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x180390 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    char pad00[0xF8];
    int loadout;
} Player;

typedef struct {
    int pad00[3];
    unsigned short flags;
    char pad0E[0x0A];
} Collider;

typedef struct {
    Player *player;
    Collider collider;
    char bounds[0x54];
    unsigned int level;
    int age;
    Object *platform;
    char link[0x60];
    unsigned char active;
    unsigned char armed;
} State;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} ClassInfo;

typedef struct {
    char pad00[0x10];
    ClassInfo *info;
} Model;

struct Object {
    Matrix matrix;
    Model *model;
    char pad44;
    unsigned char phase;
    char pad46[0x58 - 0x46];
    State *state;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    float normal[3];
    unsigned short flags;
    char pad0E[2];
    Object *object;
    int kind;
    char pad18[8];
} Contact;

typedef struct {
    unsigned char value;
} Flag;

extern Table *D_001A7EA0;

extern float sqrtf(float x);
extern float fabsf(float x);
extern Object *func_06FE68(Entry *entry, unsigned int id, Matrix *matrix, int slot);
extern void func_17A268(void *bounds, Object *object, int mode);
extern int func_01E570(float radius, float *distance, Contact *contact, const Vec4 *origin, const Vec4 *direction, unsigned int filter_mask,
                       unsigned int filter_value, unsigned int reject_flags);
extern void func_102AC0(void *link, Object *object);
extern int func_0221E8(int weapon, int loadout);
extern void func_180FE0(Object *object, unsigned char state);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline void Negate(Vec4 *out, const Vec4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static inline void CopyMatrix(Matrix *out, const Matrix *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->position.x = m->position.x;
    out->position.y = m->position.y;
    out->position.z = m->position.z;
    out->position.w = m->position.w;
}

static inline void MakeUpright(Matrix *matrix)
{
    Normalize(&matrix->forward);
    Cross(&matrix->right, &matrix->up, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static inline Flag IsUnit(const Vec4 *v)
{
    Flag unit;

    unit.value = fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 9.999999747378752e-06f;
    return unit;
}

static inline void DisableCollider(Collider *collider)
{
    collider->flags |= 8;
}

static inline void EnableCollider(Collider *collider)
{
    collider->flags &= ~8;
}

static inline Entry *FindEntry(unsigned int id)
{
    Table *table = D_001A7EA0;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static inline Object *Create(unsigned int id, Matrix *matrix)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_06FE68(entry, id, matrix, 0xFF);
}

static inline void Attach(State *state, Object *object)
{
    if (object->model->info->flags & 8 && IsUnit(&object->matrix.right).value && IsUnit(&object->matrix.up).value &&
        IsUnit(&object->matrix.forward).value) {
        state->platform = object;
        func_102AC0(state->link, object);
    } else {
        state->platform = 0;
    }
}

static inline void ResetProbe(float *distance, Contact *contact)
{
    *distance = 50.0f;
    contact->kind = 0;
}

Object *func_180390(Object *owner, const Matrix *place, unsigned int level, int retried)
{
    Player *player = owner->state->player;
    Matrix matrix;
    Contact contact;
    Vec4 origin;
    Vec4 direction;
    float distance;
    Object *object;
    State *state;
    unsigned int id;

    id = level >= 2 ? 0x7C7A2E3F : 0x9412C3E8;
    CopyMatrix(&matrix, place);
    MakeUpright(&matrix);
    object = Create(id, &matrix);
    if (object == 0) {
        if (!retried)
            func_180390(owner, place, 1, 1);
    } else {
        state = object->state;
        func_17A268(state->bounds, object, 0);
        object->state->player = player;
        object->flags &= ~0x400;
        state->level = level;
        state->active = 0;
        state->age = 0;
        state->armed = 0;
        object->phase = 0;
        ResetProbe(&distance, &contact);
        AddScaled(&origin, &matrix.position, &matrix.up, 0.30000001192092896f);
        Negate(&direction, &matrix.up);
        DisableCollider(&state->collider);
        if (!func_01E570(10.0f, &distance, &contact, &origin, &direction, 0x28, 0, 0) || (contact.flags & 4) || contact.kind == 0) {
            state->platform = 0;
            object->timer = 0.0f;
            func_180FE0(object, 5);
            EnableCollider(&state->collider);
            return object;
        }
        AddScaled(&object->matrix.position, &object->matrix.position, &direction, distance - 0.30000001192092896f);
        if (contact.kind == 2)
            Attach(state, contact.object);
        else
            state->platform = 0;
        if (!func_0221E8(13, player->loadout) && state->level != 0) {
            func_180FE0(object, 3);
            object->timer = 150.0f;
        } else {
            func_180FE0(object, 1);
            object->timer = 180.0f;
        }
        EnableCollider(&state->collider);
    }
    return object;
}
