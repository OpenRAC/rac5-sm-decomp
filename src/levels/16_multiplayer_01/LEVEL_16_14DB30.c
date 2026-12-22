/* RAC5 role
 * Symbol: func_14DB30
 * Name: SpawnExplosiveBee
 * Kind: descriptive
 * Subsystem: Weapons / Bee mine
 * Confidence: medium
 * Behavior: Creates one explosive bee at a position. It builds a matrix from
 *   the direction and the up vector D_001CCD48, looks up the class by its
 *   signature, uses another variant key from level 2 on, and returns 0 when
 *   the object cannot be made. Otherwise it places the bee 0.17 above the
 *   point, aligns it with the direction, scales it to 0.1, stores the owner, a
 *   target point 3 units in front of the creating object, the source, the slot
 *   and the level, resets its state and returns it.
 * Evidence: The signature 0xB932F1EF is that of the class ExplosiveBee;
 *   func_06F830 creates an object from a class entry and func_14FC00 scales
 *   the three axes of an object. The meaning of the source and slot values,
 *   which are only stored here, is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x14DB30; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x14DB30 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} EntryTable;

typedef struct {
    void *owner;
    Vec3 target;
    Vec3 velocity;
    int timer;
    char pad20[0x30 - 0x20];
    Vec3 offset;
    int slot;
    void *source;
    char pad44[0x4C - 0x44];
    float alpha;
    float speed;
    int state;
    char pad58[0x5C - 0x58];
    unsigned int level;
    float scale;
    char pad64[0x9C - 0x64];
    unsigned char hit;
    unsigned char stuck;
    unsigned char exploded;
} Data;

typedef struct {
    Matrix frame;
    char pad40[5];
    unsigned char state;
    char pad46[0x58 - 0x46];
    Data *data;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    unsigned int color;
    char pad6C[0x70 - 0x6C];
    float time;
} Object;

extern Vec4 D_001CCD38;
extern Vec4 D_001CCD48;
extern EntryTable *D_001B48A0;

extern float sqrtf(float x);
extern Object *func_06F830(Entry *entry, unsigned int variant, Matrix *transform, int alpha);
extern void func_14FC00(Object *object, float scale);

static inline Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001B48A0->count; i++) {
        if (D_001B48A0->entries[i].id == id)
            return &D_001B48A0->entries[i];
    }
    return 0;
}

static inline Object *Spawn(unsigned int id, unsigned int variant, Matrix *transform)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_06F830(entry, variant, transform, 0xFF);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static inline void AddTo(Vec3 *out, const Vec3 *step)
{
    out->x += step->x;
    out->y += step->y;
    out->z += step->z;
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

static inline void CrossAxes(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    float ax = a->x;
    float ay = a->y;
    float az = a->z;
    float bx = b->x;
    float by = b->y;
    float bz = b->z;

    out->x = ay * bz - az * by;
    out->y = az * bx - ax * bz;
    out->z = ax * by - ay * bx;
}

static inline void MakeFrame(Matrix *frame, const Vec4 *direction, const Vec4 *position)
{
    Copy((Vec3 *)&frame->forward, (const Vec3 *)direction);
    CrossAxes(&frame->right, &D_001CCD48, &frame->forward);
    frame->right.w = 0.0f;
    CrossAxes(&frame->up, &frame->forward, &frame->right);
    frame->up.w = 0.0f;
    frame->forward.w = 0.0f;
    Copy4(&frame->position, position);
    frame->position.w = 1.0f;
}

static inline void Align(Object *object)
{
    Normalize(&object->frame.forward);
    Cross(&object->frame.right, &D_001CCD48, &object->frame.forward);
    object->frame.right.w = 0.0f;
    Normalize(&object->frame.right);
    Cross(&object->frame.up, &object->frame.forward, &object->frame.right);
    object->frame.up.w = 0.0f;
}

Object *func_14DB30(Object *shooter, void *source, const Vec4 *position, const Vec4 *direction, int slot, unsigned int level)
{
    void *owner = shooter->data->owner;
    Vec4 heading;
    Matrix frame;
    Vec4 start;
    Vec4 target;
    Object *object;
    Data *data;

    Copy((Vec3 *)&heading, (const Vec3 *)direction);
    MakeFrame(&frame, &heading, position);
    object = Spawn(0xB932F1EF, level >= 2 ? 0x7E9CC249 : 0xB932F1EF, &frame);
    if (object == 0)
        return 0;
    start.x = frame.position.x;
    start.y = frame.position.y + 0.25f - 0.08000000566244125f;
    start.z = frame.position.z;
    Scale((Vec3 *)&target, (const Vec3 *)&shooter->frame.forward, 3.0f);
    AddTo((Vec3 *)&target, (const Vec3 *)&shooter->frame.position);
    Copy((Vec3 *)&object->frame.position, (const Vec3 *)&start);
    Copy((Vec3 *)&object->frame.forward, (const Vec3 *)&heading);
    Align(object);
    func_14FC00(object, 0.10000000149011612f);
    data = object->data;
    data->owner = owner;
    Copy(&data->target, (const Vec3 *)&target);
    Copy(&data->offset, (const Vec3 *)&D_001CCD38);
    Copy(&data->velocity, (const Vec3 *)&D_001CCD38);
    data->timer = -1;
    data->source = source;
    data->slot = slot;
    data->level = level;
    data->scale = 0.10000000149011612f;
    data->speed = 0.30000001192092896f;
    data->alpha = 255.0f;
    data->hit = 0;
    data->exploded = 0;
    data->stuck = 0;
    data->state = 0;
    object->time = 0.0f;
    object->state = 0;
    object->color = 0xFFFFFFFF;
    object->flags |= 0x4400;
    return object;
}
