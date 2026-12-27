/* RAC5 role
 * Symbol: func_073510
 * Name: SpawnBurningSkeletonParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits smoke and flame particles all over an animated object.
 *   Each call adds 4.8 to an amount and spawns one group of particles for every
 *   whole unit in it. A group starts at a random point on the line between two
 *   transforms of a random bone, scaled by the model and moved by the object's
 *   matrix. It always emits one flame particle that rises, and in one case out
 *   of five also two smoke particles with a random longer life, the last one
 *   slightly displaced. Speed and size are larger for one object class.
 * Evidence: func_0895D8 returns the bone count, func_0895E8 and func_089620
 *   return transforms of one bone, func_121BA8 transforms a point by a matrix,
 *   and func_0E26B8 spawns a particle with colors, sizes and frame counts.
 *   D_00206D88 is used as the up direction. The class with the key 0xB9CDB17C
 *   is not identified.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0736A0
 */

/* LEVEL_05.REL:0x0736A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    char pad_00[0x10];
    float scale;
} Dimensions;

typedef struct {
    char pad_00[0x1C];
    Dimensions *dimensions;
} Model;

typedef struct {
    char pad_00[4];
    Model *model;
    char pad_08[0x2C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x1C];
    unsigned int id;
} Class;

typedef struct {
    Matrix matrix;
    Class *class_40;
    unsigned char part;
} Object;

extern Vec4 D_00206D88;

extern int rand(void);
extern unsigned int func_0895D8(void);
extern Matrix *func_0895E8(unsigned int bone, int adjust);
extern Matrix *func_089620(unsigned int bone, int adjust);
extern void func_0E26B8(int blend, const Vec4 *start, const Vec4 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin,
                        unsigned int color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, unsigned int tint);
extern void func_121BA8(Vec4 *out, const Matrix *matrix, const Vec4 *in);

static __inline__ int RandomBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ const Vec4 *GetUp(void)
{
    return &D_00206D88;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void ScaleBy(Vec4 *v, float by)
{
    v->x *= by;
    v->y *= by;
    v->z *= by;
}

static __inline__ void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale(Vec4 *out, float scale, const Vec4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Emit(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind)
{
    func_0E26B8(blend, position, velocity, size, growth, life, fade, roll, spin, color, alpha, layer, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_073510(Object *object, float *amount)
{
    *amount += 4.0f * (30.0f * (1.0f / 25));
    while (*amount >= 1.0f) {
        int bone = RandomBelow(func_0895D8());
        Matrix *from = func_0895E8(bone, 0);
        Matrix *to = func_089620(bone, 0);
        Vec4 position;
        Vec4 velocity;
        float speed;
        float size;
        const Vec4 *direction;
        int roll;

        position.w = 1.0f;
        Subtract(&position, &from->position, &to->position);
        ScaleBy(&position, RandomUnit());
        Add(&position, &position, &to->position);
        ScaleBy(&position, object->class_40->parts[object->part].model->dimensions->scale);
        func_121BA8(&position, &object->matrix, &position);
        speed = RandomRange((0.0266666691750288f * STEP), (0.0533333383500576f * STEP));
        rand();
        size = RandomRange(0.05f, 0.15f);
        if (object->class_40->id == 0xB9CDB17C) {
            speed *= 2.0f;
            size *= 4.0f;
        }
        Scale(&velocity, speed, GetUp());
        Emit(0, &position, &velocity, 0.15f, 0.0f, 12.5002489f, 6.25012445f, -(0.10000000894069672f * STEP), -0.0240000002f, 0xFF4080FF, 1.0f, 1, 0x17);
        roll = RandomBelow(5);
        direction = &velocity;
        if (roll == 0) {

            unsigned int extra = RandomBelow(10);

            Emit(2, &position, direction, size, 0.0f, extra + 12.5002489f, (10.000199317932129f / STEP), -(0.10000000894069672f * STEP), (0.010000000707805157f * STEP), 0xFF808080, 1.0f, 3, 0);
            {
                Vec4 other = {position.x + RandomRange(-0.05f, 0.05f), position.y + RandomRange(-0.05f, 0.05f), position.z + RandomRange(-0.05f, 0.05f)};

                Emit(1, &other, direction, size, 0.0f, extra + 12.5002489f, (10.000199317932129f / STEP), (0.05000000447034836f * STEP), (0.010000000707805157f * STEP), 0x80808080, 1.0f, 1, 0);
            }
        }
        *amount -= 1.0f;
    }
}
