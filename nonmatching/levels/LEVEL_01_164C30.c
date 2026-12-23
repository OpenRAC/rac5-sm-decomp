/* RAC5 role
 * Symbol: func_164C30
 * Name: CreateAttachedEffect
 * Kind: descriptive
 * Subsystem: Effects / Creation
 * Confidence: medium
 * Behavior: Creates one of two effect objects, chosen at random with the
 *   other as fallback, in a frame built from the given front vector and
 *   position. It stores the owner, an optional link that also sets a flag,
 *   an optional time and an optional size, and when the target object
 *   allows it and its three axes have unit length it stores the target and
 *   the offset of the effect relative to one of its parts. Returns the new
 *   object or 0.
 * Evidence: The class with id 0x3FDD057B is searched in the table at
 *   D_00206D90 and func_07C558 creates the object. func_123BA8 inverts the
 *   matrix of the target and func_128118 converts the position into the
 *   frame returned by func_126890. What flag 8 of the class information
 *   stands for is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x164C30; 13 USA placements
 */

/* USA LEVEL_01.REL:0x164C30, 1224 bytes, 13 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1224 bytes; 2 differing words by position, 2 after alignment; first difference
 * +0x1B8. No matching credit.
 * Remaining difference: one exchanged pair: the store of position.w comes before the store
 * of position.x in retail. The body is exact when position.w is written once more after the
 * w fields of the three axes, but retail holds only one store of it (blocker 19).
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_01:0x164C30 -- creates one of two effects at random at a point: builds its frame around the given front vector, stores the owner, the link and two optional settings, and attaches the effect to the given object when that object has an unscaled frame. */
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

extern Vec4 D_00217E88;
extern Table *D_00206D90;

extern int rand(void);
extern float sqrtf(float x);
extern Object *func_07C558(Entry *entry, unsigned int id, Matrix *matrix, int slot);
extern void func_123BA8(Vec4 *out, Matrix *matrix);
extern void func_126890(Matrix *out, Target *target, int part);
extern void func_128118(Vec3 *out, Object *object, Matrix *matrix);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Place(Vec4 *out, const Vec3 *in)
{
    float y = in->y;
    float x = in->x;
    float z = in->z;
    float w = 1.0f;

    out->x = x;
    out->w = w;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(Vec4 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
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
    Cross(&out->right, &D_00217E88, &out->front);
    out->right.w = 0.0f;
    Normalize(&out->right);
    Cross(&out->up, &out->front, &out->right);
    out->up.w = 0.0f;
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    Table *table = D_00206D90;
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
    return func_07C558(entry, key, matrix, 0xFF);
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

Object *func_164C30(int owner, Vec3 *position, Vec3 *front, Target *target, int link, float timer, float size)
{
    Matrix matrix;
    Matrix part;
    Object *object;
    Effect *effect;
    int pick;

    BuildFrame(&matrix, front);
    Place(&matrix.position, position);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.front.w = 0.0f;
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
            func_123BA8(effect->inverse, &target->matrix);
            func_126890(&part, effect->target, 0);
            func_128118(&effect->offset, object, &part);
        } else {
            effect->target = 0;
        }
    }
    return object;
}
