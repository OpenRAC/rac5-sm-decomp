/* RAC5 role
 * Symbol: func_162B40
 * Name: CrossbowShot_Create
 * Kind: descriptive
 * Subsystem: Weapons / Crossbow
 * Confidence: high
 * Behavior: Creates a crossbow shot at the end of its flight: the given
 *   distance along the direction, with the object turned that way. With a
 *   target the shot sticks to it and keeps its place relative to the target;
 *   without a hit it finishes at once; on a hit without a target it either
 *   sticks for 150 frames or, with a weapon upgrade, looks for the nearest
 *   object in front of the surface that nothing blocks and fires a child shot
 *   at it. It then emits four spark sprites at the start point, starts two
 *   trails from start to end and returns the object, or 0 when no object could
 *   be made.
 * Evidence: LEVEL_01_1639E8 is CrossbowShot::update and uses the same
 *   record; it and CrossbowGun::update (LEVEL_01_162208) call this function
 *   with owner, position, direction, distance and configuration. func_024C98
 *   is read as an upgrade test from its arguments (slot 9, upgrade 0x17),
 *   func_01C3E8 collects objects in a radius, func_1118C8 tests a segment
 *   against the level grid and func_108B78 builds a trail. The meaning of the
 *   pointer at 0x48 of the target is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x162B40; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x162B40 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct Object Object;

typedef struct {
    Matrix matrix;
    char pad_40[0xB8];
    int level;
    char pad_FC[0x4A0];
    Object *model;
} Player;

typedef struct {
    unsigned int colours[2];
} BoltConfig;

typedef struct {
    char pad_00[0x5C];
} Trail;

typedef struct {
    char pad_00[0x34];
} Glow;

typedef struct {
    Player *owner;
    Object *target;
    unsigned int level;
    BoltConfig *config;
    Vec3 origin;
    char rotation[0x30];
    float local[12];
    char beams[0xB4];
    float delays[3];
    Trail trails[2];
    Vec3 points[3];
    int targets[4];
    Glow glow;
    unsigned char homing;
    unsigned char trail_on;
    unsigned char is_child;
    unsigned char sparks_on;
    unsigned char beam_on[3];
    unsigned char beam_hit[3];
    unsigned char beams_done;
    unsigned char target_count;
} Shot;

typedef struct {
    char pad_00[0x20];
    void *shape;
} ClassInfo;

struct Object {
    Matrix matrix;
    ClassInfo *cls;
    char pad_44[1];
    unsigned char state;
    char pad_46[2];
    void *parent;
    char pad_4C[0xC];
    Shot *shot;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
    char pad_74[3];
    unsigned char alpha;
};

typedef struct {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x1C];
} Class;

typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int count;
} Table;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 direction;
} Segment;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float size;
    float f_1C;
    float life;
    float fade_time;
    float fade_rate;
    float cosine;
    float sine;
    float sine_step;
    float cosine_step;
    float growth;
    unsigned int colour;
    float f_44;
    float f_48;
    int f_4C;
} Particle;

/* One place for three values that are never needed at the same time. */
typedef union {
    Matrix matrix;
    Object *list[16];
    Vec4 start;
} Work;

typedef struct {
    char pad_00[0x94];
    int glow_94;
    char pad_98[0xB4];
    int glow_14C;
} Textures;

extern Table *D_00206D90;
extern unsigned int D_00207544;
extern unsigned int D_00207548;
extern int D_0020754C;
extern int D_00207550;
extern unsigned int D_00207554;
extern unsigned int D_00207558;
extern Vec3 D_00217E78;
extern Vec4 D_00217E88;
extern char D_0021FCC8[];
extern char D_0021FCE0[];
extern Textures D_00297DC0;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_01C3E8(Object **out, int max, const Vec4 *position, int include, int exclude, int kinds, int shape, float radius);
extern int func_024C98(int a, int b, int c);
extern Object *func_07C558(Class *cls, unsigned int key, Matrix *matrix, int flags);
extern void func_080780(Object *object, Vec4 *position, int follow, int drift);
extern Particle *func_097658(int *granted, int emitter, int count);
extern void func_108B78(Trail *trail, unsigned int texture, const Vec3 *from, const Vec3 *to, const void *params);
extern void func_108D50(Trail *trail, unsigned int colour);
extern int func_1118C8(const Segment *segment, float *distance);
extern float func_123A08(const Vec4 *a, const Vec4 *b, int normalized);
extern void func_123BA8(void *dst, const Object *src);
extern void func_126890(Matrix *out, Object *object, int part);
extern void func_128118(float *out, const Object *a, const Matrix *b);
extern void func_164708(Glow *glow, Object *object);
Object *func_162B40(Player *owner, const Vec3 *position, const Vec4 *direction, float range, BoltConfig *config, Object *target, int level, int homing, int found, unsigned char is_child);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float Random(float low, float high)
{
    float range = high - low;

    return RandomUnit() * range + low;
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyPoint(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static inline void Copy3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyAll(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline float Difference(float a, float b, float c, float d)
{
    return a * b - c * d;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = Difference(a->y, b->z, a->z, b->y);
    out->y = Difference(a->z, b->x, a->x, b->z);
    out->z = Difference(a->x, b->y, a->y, b->x);
}

static inline float Along(float start, float step, float k)
{
    return start + step * k;
}

static inline void Advance(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = Along(a->x, b->x, k);
    d->y = Along(a->y, b->y, k);
    d->z = Along(a->z, b->z, k);
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Normalize(Vec4 *v)
{
    float squared = Dot(v, v);
    float length;
    float scale;

    if (squared < 2.384185791015625e-7f)
        return 0.0f;
    length = Sqrt(squared);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static inline Matrix *GetMatrix(Object *object)
{
    return &object->matrix;
}

static inline Vec4 *Position(Matrix *m)
{
    return &m->position;
}

static inline Vec4 *Right(Matrix *m)
{
    return &m->right;
}

static inline Vec4 *Up(Matrix *m)
{
    return &m->up;
}

static inline Vec4 *Front(Matrix *m)
{
    return &m->front;
}

static inline void CompleteBasis(Matrix *m, const Vec4 *up)
{
    Cross(Right(m), up, Front(m));
    Right(m)->w = 0.0f;
    Normalize(Right(m));
    Cross(Up(m), Front(m), Right(m));
}

static inline void SetAffine(Matrix *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->front.w = 0.0f;
    m->position.w = 1.0f;
}

static inline Class *FindClass(unsigned int key)
{
    Table *table = D_00206D90;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->classes[i].key == key)
            return &table->classes[i];
    }
    return 0;
}

static inline Object *Create(unsigned int key)
{
    Class *cls = FindClass(key);

    if (cls == 0)
        return 0;
    return func_07C558(cls, key, 0, 0xFF);
}

static inline float CosSin(float *cosine, float angle)
{
    float s;

    *cosine = cosf(angle);
    s = Sqrt(1.0f - *cosine * *cosine);
    if (angle < 0.0f)
        s = -s;
    return s;
}

static inline void InitSprite(Particle *p, const Vec4 *position, const Vec3 *velocity, float size, float life, float fade_time, float growth, unsigned int colour)
{
    Copy3(&p->position, (const Vec3 *)position);
    Copy3(&p->velocity, velocity);
    p->size = size;
    p->f_1C = 0.0f;
    p->life = life;
    p->fade_time = fade_time;
    p->growth = growth;
    p->colour = colour;
    p->f_44 = 0.0f;
    p->f_48 = 0.0f;
    p->f_4C = 0;
    p->fade_rate = (float)(p->colour >> 24) / fade_time;
}

static inline void SetRotation(Particle *p, float angle, float step)
{
    float c;

    p->sine = CosSin(&c, angle);
    p->cosine = c;
    p->sine_step = CosSin(&c, step);
    p->cosine_step = c;
}

static inline void SetTexture(unsigned int *state, int texture)
{
    *state = (*state & 0xF800FFFF) | (texture << 16);
}

static inline void Stick(Object *object, Shot *shot)
{
    object->timer = 150.0f;
    object->state = 1;
    shot->is_child = 1;
    func_164708(&shot->glow, object);
}

Object *func_162B40(Player *owner, const Vec3 *position, const Vec4 *direction, float range, BoltConfig *config, Object *target, int level, int homing, int found, unsigned char is_child)
{
    Object *object = Create(0xF8426710);
    Vec4 end;
    int granted;
    Work work;

    if (object == 0)
        return 0;
    CopyAll(Front(GetMatrix(object)), direction);
    CompleteBasis(GetMatrix(object), &D_00217E88);
    SetAffine(GetMatrix(object));
    Advance((Vec3 *)&end, position, (const Vec3 *)direction, range - -0.2f);
    CopyPoint(Position(GetMatrix(object)), (Vec3 *)&end);
    {
        Shot *shot = object->shot;
        unsigned int i;

        shot->level = level;
        shot->config = config;
        shot->homing = homing;
        shot->owner = owner;
        shot->is_child = is_child;
        shot->sparks_on = 0;
        shot->target_count = 0;
        object->alpha = 100;
        for (i = 0; i < 3; i++) {
            shot->beam_on[i] = 0;
            shot->delays[i] = Random(2.0f, 4.0f);
        }
        shot->beams_done = 0;
        Copy3(&shot->origin, position);
        if (homing && !is_child)
            Advance(&shot->origin, &shot->origin, (Vec3 *)&owner->matrix.up, -0.3f);
        if (target != 0) {
            if (target->parent != 0) {
                shot->target = target;
                object->state = 0;
            } else {
                shot->target = target;
                object->timer = 150.0f;
                object->state = 1;
                shot->is_child = 0;
                func_164708(&shot->glow, object);
                func_123BA8(shot->rotation, shot->target);
                func_126890(&work.matrix, shot->target, 0);
                func_128118(shot->local, object, &work.matrix);
            }
        } else if (!found) {
            shot->target = 0;
            object->state = 3;
        } else if (func_024C98(9, 0x17, shot->owner->level)) {
            Vec4 back;
            Vec4 center;
            Vec4 delta;
            Vec4 point;
            Object *best = 0;
            float best_distance = 1.0000000150474662e+30f;
            int count;
            unsigned int j;

            back.x = -direction->x;
            back.y = -direction->y;
            back.z = -direction->z;
            Advance((Vec3 *)&center, (Vec3 *)&end, (Vec3 *)&back, 5.0f);
            count = func_01C3E8(work.list, 16, &center, 0x429, 1, 2, 1, 5.0f);
            for (j = 0; j < count; j++) {
                Object *other = work.list[j];
                Segment segment;
                float hit;
                float distance;
                float limit = 1.5707964f;

                if (other == owner->model)
                    continue;
                if (other->cls->shape == 0)
                    continue;
                func_080780(other, &point, 0, 0);
                Subtract((Vec3 *)&delta, (Vec3 *)&point, (Vec3 *)&end);
                delta.w = 1.0f;
                distance = Normalize(&delta);
                if (fabsf(func_123A08(&back, &delta, 1)) > limit)
                    continue;
                Copy3(&segment.start, (Vec3 *)&object->matrix.position);
                Copy3(&segment.end, (Vec3 *)&point);
                Subtract(&segment.direction, &segment.end, &segment.start);
                Advance(&segment.start, &segment.start, &segment.direction, 0.05f);
                if (func_1118C8(&segment, &hit) != -1)
                    continue;
                if (best == 0) {
                    best = other;
                    best_distance = distance;
                } else if (distance < best_distance) {
                    best = other;
                    best_distance = distance;
                }
            }
            if (best != 0) {
                func_162B40(shot->owner, (Vec3 *)&object->matrix.position, &delta, best_distance, shot->config, best, shot->level, shot->homing != 0, 1, 1);
                shot->target = 0;
                object->state = 3;
                shot->is_child = 1;
                object->flags |= 0x20;
                shot->sparks_on = 1;
            } else {
                shot->target = 0;
                Stick(object, shot);
            }
        } else {
            shot->target = 0;
            Stick(object, shot);
        }
        {
            Particle *particle;
            unsigned int k;

            Copy(&work.start, &shot->origin);
            work.start.w = 0.0f;
            particle = func_097658(&granted, D_0020754C, 1);
            if (particle != 0) {
                InitSprite(particle, &work.start, &D_00217E78, 1.5f, 10.000199317932129f, 7.500149250030518f, 0.0f, 0xFF2040FF);
                SetRotation(particle, Random(-3.1415927f, 3.1415927f), 0.0f);
            }
            for (k = 0; k < 2; k++) {
                particle = func_097658(&granted, D_00207550, 1);
                if (particle != 0) {
                    InitSprite(particle, &work.start, &D_00217E78, 1.0f, 10.000199317932129f, 7.500149250030518f, 0.0f, 0xFF2040FF);
                    SetRotation(particle, Random(-3.1415927f, 3.1415927f), 0.0f);
                }
            }
            particle = func_097658(&granted, D_0020754C, 1);
            if (particle != 0) {
                InitSprite(particle, &work.start, &D_00217E78, 0.5f, 10.000199317932129f, 7.500149250030518f, 0.0f, 0xFF80C0FF);
                SetRotation(particle, Random(-3.1415927f, 3.1415927f), 0.0f);
            }
        }
        func_108B78(&shot->trails[0], D_00207544, &shot->origin, (Vec3 *)&object->matrix.position, D_0021FCC8);
        func_108D50(&shot->trails[0], shot->config->colours[0]);
        func_108B78(&shot->trails[1], D_00207548, &shot->origin, (Vec3 *)&object->matrix.position, D_0021FCE0);
        func_108D50(&shot->trails[1], shot->config->colours[1]);
        SetTexture(&D_00207554, D_00297DC0.glow_14C);
        SetTexture(&D_00207558, D_00297DC0.glow_94);
        shot->trail_on = 1;
    }
    return object;
}
