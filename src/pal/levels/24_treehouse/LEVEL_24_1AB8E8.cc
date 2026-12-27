/* RAC5 role
 * Symbol: func_1AB8E8
 * Name: UpdateBurnMarks
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a burn effect. It drops every mark whose
 *   object is gone, by moving the start of the list or by copying the last
 *   mark over it. For a mark with more than half of its time left it finds the
 *   place on the object, or the stored place when there is no object, and
 *   emits an orange flame at two points along the surface normal, sometimes
 *   with two grey smoke particles. For a mark that is just below half of its
 *   time it draws one cone of light at the stored place.
 * Evidence: An accepted setup function passes this function as the callback
 *   of a mark effect and creates the light effect D_001DA4A8 used here with
 *   func_0D97D8. func_11B978 turns the three stored vectors by the matrix of
 *   the object, and func_0DBF98 emits the particles. The weapon behind the
 *   effect is not named here.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x1ACD08
 */

/* LEVEL_24.REL:0x1ACD08 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    float f[16];
};

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x28];
    unsigned int flags;
};

struct Frame {
    Vec3 position;
    Vec3 side;
    Vec3 normal;
};

struct Mark {
    float time;
    char pad_04[0xC];
    Frame frame;
    Object *object;
};

struct Batch {
    Batch *previous;
    Batch *next;
    Mark *marks;
    unsigned short first;
    unsigned short count;
};

struct Glow {
    Matrix *matrix;
    float angle;
    float radius;
    void *definition;
};

struct Flag {
    unsigned char on;
};

extern "C" {
extern unsigned int D_001DA4A8;
extern Matrix D_001E8B40;
extern Vec4 D_001E8C08;
extern const float D_001F6D28[2];
extern char D_003629F8[];

extern int rand(void);
extern void func_0D97D8(unsigned int *key, Glow *glow, int count, float a, float b);
extern void func_0DBF98(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);
extern void func_11B978(Vec3 *out, const Object *matrix, const Vec3 *in, int count);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline int RandomBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

static inline const Vec4 *GetUp(void)
{
    return &D_001E8C08;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void CopyPoint(Vec4 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void AddScaled(Vec4 *out, const Vec3 *base, const Vec3 *offset, float scale)
{
    float x = offset->x * scale;
    float y = offset->y * scale;
    float z = offset->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

static inline void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Scale(Vec4 *out, float scale, const Vec4 *v)
{
    Set(out, scale * v->x, scale * v->y, scale * v->z);
}

static inline void Emit(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind)
{
    func_0DBF98(blend, position, velocity, size, growth, life, fade, roll, spin, color, alpha, layer, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

static inline Flag IsGone(const Object *object)
{
    Flag gone;
    unsigned int flags = object->flags;

    gone.on = 0;
    if ((flags & 0x2E) || ((flags ^ 1) & 1))
        gone.on = 1;
    return gone;
}

static inline void CopyMatrix(float *out, const float *in)
{
    out[8] = in[8];
    out[9] = in[9];
    out[10] = in[10];
    out[11] = in[11];
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[12] = in[12];
    out[13] = in[13];
    out[14] = in[14];
    out[15] = in[15];
}

static inline void DrawGlow(unsigned int *key, Glow *glow, int count)
{
    func_0D97D8(key, glow, count, 0.0f, 0.0f);
}

extern "C" void func_1AB8E8(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Mark *first = batch->marks;
        Mark *mark = first + batch->first;
        Mark *last = mark + batch->count;

        do {
            Object *object = mark->object;

            if (object != 0 && IsGone(object).on) {
                if (mark == first) {
                    first++;
                    mark++;
                } else {
                    last--;
                    *mark = *last;
                }
            } else {
                if (mark->time > 0.5f) {
                    unsigned int i;

                    for (i = 0; i < 2; i++) {
                        Frame frame;
                        Vec4 point;
                        Vec4 velocity;
                        const Vec4 *direction = &velocity;
                        float speed;
                        int life;
                        float size;

                        if (object != 0) {
                            func_11B978(&frame.position, object, &mark->frame.position, 3);
                            Add(&frame.position, &frame.position, &object->position);
                        } else {
                            Copy(&frame.position, &mark->frame.position);
                            Copy(&frame.side, &mark->frame.side);
                            Copy(&frame.normal, &mark->frame.normal);
                        }
                        const Vec4 *position = &point;
                        AddScaled(&point, &frame.position, &frame.normal, D_001F6D28[i]);
                        point.w = 1.0f;
                        speed = RandomRange((0.0266666691750288f * STEP), (0.0533333383500576f * STEP));
                        life = RandomBelow(2) + 2;
                        size = RandomRange(0.01f, 0.02f);
                        Scale(&velocity, speed, GetUp());
                        Emit(0, position, direction, 0.15f, 0.0f, life, life * 0.5f, -(0.10000000894069672f * STEP), -0.0240000002f, 0xFF4080FF, 1.0f, 1, 0x17);
                        if (RandomBelow(5) == 0) {
                            unsigned int extra = RandomBelow(life);

                            func_0DBF98(2, position, direction, size, 0.0f, life + extra, life * 0.666f, -(0.10000000894069672f * STEP), (0.0033333336468786f * STEP), 0xFF808080, 1.0f, 3, 0, 0.0f, 1, 0, 0, 0xFFFFFFFF);
                            {
                                Vec4 other;
                                Vec4 jitter = { 0.0f };

                                jitter.x = point.x + RandomRange(-0.05f, 0.05f);
                                jitter.y = point.y + RandomRange(-0.05f, 0.05f);
                                jitter.z = point.z + RandomRange(-0.05f, 0.05f);
                                other = jitter;
                                Emit(1, &other, direction, size, 0.0f, life + extra, life * 0.666f, (0.05000000447034836f * STEP), (0.0033333336468786f * STEP), 0x80808080, 1.0f, 1, 0);
                            }
                        }
                    }
                } else if (mark->time > 0.45f) {
                    Glow glow;
                    Matrix matrix;
                    unsigned int key[2];

                    glow.angle = 0.0872664675116539f;
                    glow.definition = D_003629F8;
                    CopyMatrix(matrix.f, D_001E8B40.f);
                    CopyPoint((Vec4 *)&matrix.f[12], &mark->frame.position);
                    glow.matrix = &matrix;
                    glow.radius = 0.15f;
                    key[0] = D_001DA4A8;
                    key[1] = 0;
                    DrawGlow(key, &glow, 3);
                }
                mark++;
            }
        } while (mark != last);
    }
}
