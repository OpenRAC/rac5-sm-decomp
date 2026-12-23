/* RAC5 role
 * Symbol: func_05E010
 * Name: DrawBoneSparkles
 * Kind: descriptive
 * Subsystem: Effects / Bone sparkles
 * Confidence: medium
 * Behavior: Looks up the sparkle entry of an object and does nothing without
 *   one. It runs the entry's prepare callback, derives a skip chance between
 *   30 and 90 percent and a size factor from the distance to the camera, and
 *   then, for each configured sparkle, picks a point at a random place along a
 *   bone, transforms it by the object's matrix and draws a sprite with a
 *   random size in the configured range. Hidden and listed bones are left out.
 * Evidence: func_05E580 searches a table of sixteen-byte entries by object,
 *   func_070370 and func_0703A8 return a bone matrix and its parent's matrix,
 *   func_0E7D18 is a cube root, and func_07E6F8 draws the sprite with the
 *   flags D_0014AD70 for the view chosen in D_0014B0F4. The use of the second
 *   random range and which effect owns the table are still unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x05E010, LEVEL_21.REL + 0x05E010; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x05E010 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x20];
    Vec4 at;
    Vec4 pos;
} Matrix;

typedef struct {
    char pad_00[0x10];
    float scale;
} Mesh;

typedef struct {
    char pad_00[0x1C];
    Mesh *mesh;
} Model;

typedef struct {
    char pad_00[4];
    Model *model;
    char pad_08[0x2C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
} Class;

typedef struct {
    Matrix matrix;
    Class *class_info;
    unsigned char part;
} Object;

typedef struct {
    unsigned int count;
    float min_size;
    float max_size;
    unsigned int color;
    int min_life;
    int max_life;
    char pad_18[8];
    unsigned int *skipped;
    unsigned int skipped_count;
} Sparkles;

typedef struct {
    Object *object;
    void (*prepare)(Object *object);
    Sparkles *sparkles;
    unsigned char *visible;
} Effect;

typedef struct RenderContext RenderContext;

extern "C" {
extern unsigned int D_0014AD70;
extern struct { unsigned int value; } D_0014B0F4;

extern int rand(void);
extern float sqrtf(float x);
extern Effect *func_05E580(Object *object);
extern unsigned int func_070360(void);
extern void func_000B58(unsigned int camera);
extern Matrix *func_000CB0(void);
extern float func_0E7D18(float x);
extern Matrix *func_070370(unsigned int index, int enabled);
extern Matrix *func_0703A8(unsigned int index, int adjust);
extern void func_0EAA88(Vec4 *dst, const Matrix *matrix, const Vec4 *v);
extern RenderContext *func_07D2C0(unsigned int slot, int alternate);
extern void func_07E6F8(RenderContext *context, const Vec4 *position, unsigned int effect_flags, float width, float height, unsigned int color, int depth_offset);
void func_05E010(Object *object);
}

static inline void Subtract(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec4 *d, const Vec4 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline void Scale(Vec4 *d, float k)
{
    d->x *= k;
    d->y *= k;
    d->z *= k;
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x;
    float y;
    float z;

    x = a->x - b->x;
    y = a->y - b->y;
    z = a->z - b->z;
    return x * x + y * y + z * z;
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    return Sqrt(DistanceSquared(a, b));
}

template <class T>
static inline const T &Max(const T &a, const T &b)
{
    return a < b ? b : a;
}

template <class T>
static inline const T &Min(const T &a, const T &b)
{
    return b < a ? b : a;
}

static inline float Random(void)
{
    return rand() * 4.656613e-10f;
}

static inline float RandomUnit(void)
{
    return rand() * 4.6566123e-10f;
}

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline int RandomInt(int low, int high)
{
    if (high == low)
        return low;
    return low + rand() % (high - low);
}

static inline float GetScale(const Object *object)
{
    return object->class_info->parts[object->part].model->mesh->scale;
}

static inline void SelectViews(unsigned int mask)
{
    D_0014B0F4.value = mask;
}

static inline bool IsViewSelected(unsigned int view)
{
    return (D_0014B0F4.value & (1 << view)) != 0;
}

static inline void DrawSprite(const Vec4 *position, unsigned int flags, float size, unsigned int color)
{
    unsigned int slot;

    for (slot = 0; slot < 1; slot++) {
        if (IsViewSelected(slot))
            func_07E6F8(func_07D2C0(slot, 0), position, flags, size, size, color, 0);
    }
}

static inline const Vec4 *GetCameraPosition(void)
{
    return &func_000CB0()->pos;
}

static inline void SetChance(float &chance, float distance)
{
    chance = (distance - 8.0f) * 1.8f;
    chance = Max(chance, 30.0f);
    chance = Min(chance, 90.0f);
}

void func_05E010(Object *object)
{
    float chance[4];
    float growth[4];
    Vec4 position;
    Effect *effect;
    Sparkles *sparkles;
    unsigned int bones;
    unsigned int *skipped;
    unsigned int skipped_count;

    effect = func_05E580(object);
    if (effect == 0)
        return;
    if (effect->prepare != 0)
        effect->prepare(object);
    sparkles = effect->sparkles;
    bones = func_070360();
    skipped = sparkles->skipped;
    skipped_count = sparkles->skipped_count;
    for (unsigned int i = 0; i < 1; i++) {
        func_000B58(i);
        SetChance(chance[i], Distance(GetCameraPosition(), &object->matrix.pos));
        growth[i] = chance[i] > 31.0f ? func_0E7D18(chance[i] - 30.0f) : 1.0f;
        chance[i] *= 0.01f;
    }
    for (unsigned int n = 0; n < sparkles->count; n++) {
        unsigned int bone;
        float roll;

        bone = n % bones;
        if (effect->visible != 0 && effect->visible[bone] == 0)
            continue;
        roll = RandomUnit();
        for (unsigned int i = 0; i < skipped_count; i++) {
            if (skipped[i] == bone)
                goto next;
        }
        for (unsigned int i = 0; i < 1; i++) {
            Matrix *end;
            Matrix *start;
            float length;
            float size;

            if (roll < chance[i])
                continue;
            end = func_070370(bone, 0);
            start = func_0703A8(bone, 0);
            Subtract(&position, &end->pos, &start->pos);
            Scale(&position, Random());
            Add(&position, &start->pos);
            Scale(&position, GetScale(object));
            func_0EAA88(&position, &object->matrix, &position);
            length = Sqrt(LengthSquared(&object->matrix.at) * LengthSquared(&end->at));
            int life = RandomInt(sparkles->min_life, sparkles->max_life); /* the number is drawn and not used */
            size = RandomFloat(sparkles->min_size * length, sparkles->max_size * length) * growth[i];
            SelectViews(1 << i);
            DrawSprite(&position, D_0014AD70, size, sparkles->color);
        }
next:;
    }
}
