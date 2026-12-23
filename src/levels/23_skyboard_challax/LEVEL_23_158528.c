/* RAC5 role
 * Symbol: func_158528
 * Name: CreateAttachedEffect
 * Kind: descriptive
 * Subsystem: Effects / Creation
 * Confidence: medium
 * Behavior: Creates one of two effect objects, chosen at random with the
 *   other as fallback, in a frame built from the given front vector and
 *   position. It stores the owner, an optional link that also sets a flag, an
 *   optional time and an optional size, and when the target object allows it
 *   and its three axes have unit length it stores the target and the offset of
 *   the effect relative to one of its parts. Returns the new object or 0.
 * Evidence: The class with id 0x3FDD057B is searched in the table at
 *   D_001DA190 and func_073978 creates the object. func_1149B0 inverts the
 *   matrix of the target and func_118E40 converts the position into the frame
 *   returned by func_117540. What flag 8 of the class information stands for
 *   is not known. The frame is built with the same steps as in
 *   LEVEL_01:0x179D40, which creates another attached effect.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x158528; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x158528 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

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
    char pad00[0x3C];
    unsigned int flags;
} Info;

typedef struct {
    char pad00[0x10];
    Info *info;
} Class;

typedef struct {
    Matrix matrix;
    Class *type;
} Target;

typedef struct {
    int owner;
    char pad04[4];
    float size;
    char pad0C[4];
    int link;
    Target *target;
    Vec4 inverse[3];
    Vec3 offset;
} Effect;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    Effect *effect;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Object;

typedef struct {
    unsigned char on;
} Flag;

extern Vec4 D_001EB008;
extern Table *D_001DA190;

extern int rand(void);
extern float sqrtf(float x);
extern Object *func_073978(Entry *entry, unsigned int id, Matrix *matrix, int slot);
extern void func_1149B0(Vec4 *out, Matrix *matrix);
extern void func_117540(Matrix *out, Target *target, int part);
extern void func_118E40(Vec3 *out, Object *object, Matrix *matrix);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetPosition(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (squared < 2.384185791015625e-7f)
        return;
    length = Sqrt(squared);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void BuildFrame(Matrix *out, const Vec3 *dir)
{
    out->front.x = dir->x;
    out->front.y = dir->y;
    out->front.z = dir->z;
    Cross(&out->right, &D_001EB008, &out->front);
    out->right.w = 0.0f;
    Normalize(&out->right);
    Cross(&out->up, &out->front, &out->right);
    out->up.w = 0.0f;
}

static __inline__ void SetLastColumn(Matrix *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->front.w = 0.0f;
    m->position.w = 1.0f;
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    Table *table = D_001DA190;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static __inline__ Object *Create(unsigned int key, unsigned int id, Matrix *matrix)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_073978(entry, key, matrix, 0xFF);
}

static __inline__ Flag IsUnit(const Vec4 *v)
{
    Flag unit;

    unit.on = __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 0.00001f;
    return unit;
}

static __inline__ int RandomBit(void)
{
    return (rand() >> 30) != 0;
}

Object *func_158528(int owner, Vec3 *position, Vec3 *front, Target *target, int link, float timer, float size)
{
    Matrix matrix;
    Matrix part;
    Object *object;
    Effect *effect;
    int pick;

    BuildFrame(&matrix, front);
    SetLastColumn(&matrix);
    SetPosition(&matrix.position, position);
    pick = RandomBit();
    object = Create(pick ? 0x44349A06 : 0xDD3DCBBC, 0x3FDD057B, &matrix);
    if (object == 0)
        object = Create(pick ? 0xDD3DCBBC : 0x44349A06, 0x3FDD057B, &matrix);
    if (object != 0) {
        effect = object->effect;
        effect->owner = owner;
        effect->link = link;
        if (link != 0)
            object->flags |= 0x20;
        if (timer != 0.0f)
            object->timer = timer;
        if (size != 0.0f)
            effect->size = size;
        if (target != 0 && (target->type->info->flags & 8) && IsUnit(&target->matrix.right).on && IsUnit(&target->matrix.up).on
            && IsUnit(&target->matrix.front).on) {
            effect->target = target;
            func_1149B0(effect->inverse, &target->matrix);
            func_117540(&part, effect->target, 0);
            func_118E40(&effect->offset, object, &part);
        } else {
            effect->target = 0;
        }
    }
    return object;
}
