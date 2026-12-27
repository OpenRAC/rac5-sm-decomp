/* RAC5 role
 * Symbol: func_1806F8
 * Name: UpdateMeleeObject
 * Kind: descriptive
 * Subsystem: Player / Melee attack
 * Confidence: high
 * Behavior: Runs once per frame for the melee object of the hero. It stops a
 *   leftover sound, runs the effect of the worn armor set (electric arcs and
 *   sparks, drops, a ring of objects placed on the ground, a wave, glowing
 *   motes), measures how far the end of the object moved since the last frame,
 *   tests the swing for hits during the attack moves, starts the ground strike
 *   for one of them and lets an impact shake fade out over six frames.
 * Evidence: LEVEL_01_1C71C8 installs this address as the update handler of
 *   the object. The switch uses the armor index at 0x5D0 of the hero,
 *   func_10DAD0 returns the control points between two bones, func_10D5E8
 *   tests them for hits and func_181928 is the ground strike. The names of the
 *   armor sets and of the attack moves were not established.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x181A70
 */

/* LEVEL_16.REL:0x181A70 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    Vec3 normal;
    int color;
    void *object;
    int kind;
} Contact;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 direction;
} Segment;

typedef struct {
    float speed;
    float spread;
    float gravity;
    float lift;
} ArcParams;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0xA8];
    Vec3 nearPoint;
    Vec3 farPoint;
    char padC0[0xC];
} Work;

typedef struct {
    Matrix matrix;
    char pad40[0xC0];
    short type;
    char pad102[6];
    unsigned short action;
    char pad10A[0x492];
    void *target;
    char pad5A0[0x30];
    int armor;
    char pad5D4[0x38C];
    unsigned long flags;
} Hero;

typedef struct {
    Hero *owner;
    Work work;
    Vec3 swing;
    char padDC[0x18];
    void *sound;
    unsigned char fired;
    unsigned char spawned;
    unsigned char updated;
    signed char countdown;
    char padFC[2];
    unsigned char shake;
} State;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float time;
} Object;

extern "C" {
extern Sound *D_001A3B08;
extern unsigned int D_001CBBC0[];
extern const Vec3 D_001D92E0[8];
extern ArcParams D_001D93A0;
extern char D_001D93C0[];
extern const Vec4 D_001CCD28;
extern const Vec4 D_001CCD38;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int func_01E480(float depth, float *out, Contact *contact, Vec3 *point, int mask, int value);
extern Matrix *func_037450(Hero *hero);
extern int func_05D640(Hero *hero);
extern float func_06FB28(void *target);
extern void func_070018(Object *object, void *point, int id);
extern void func_073518(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, int prio, int b0,
                        float volume, float pitch, float near, float far);
extern void func_073680(void *sound);
extern void func_0D4290(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);
extern void func_0EA800(Vec3 *origin, Vec3 *direction, ArcParams *params, unsigned int *colors);
extern int func_0F24E0(const Segment *segment, float *distance);
extern void func_1044F0(Vec3 *out, Hero *matrix, Vec3 *v);
extern void func_10D5E8(Work *work, Object *owner, void *ignore, Vec3 *points, unsigned int count, float radius, void *handler);
extern float func_10DAD0(Work *work, Vec3 *points, Object *object);
extern void *func_1258C8(Hero *owner, Vec3 *position, Vec3 *front, void *target, int link, float timer, float size);
extern void *func_1789B8(float scale, float life, Object *owner, Vec4 *point, Vec4 *front, int tag);
extern void func_181928(Object *object, Hero *hero);
extern void func_182BC0(Object *object, Vec4 *point, float range);
extern unsigned int func_189190(void);
extern void func_1891A0(Object *object);
extern void func_189248(void);
extern void func_18C828(Vec3 *point, int flag);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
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

static inline void PlaySound(Object *object, Sound *sound, void **handle)
{
    if (sound != 0)
        func_073518(object, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void Advance(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Scale(Vec3 *d, float k, const Vec3 *a)
{
    Set(d, k * a->x, k * a->y, k * a->z);
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void GetDirection(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f) {
        Copy(out, fallback);
    } else {
        float length = Sqrt(square);
        float k = 1.0f / length;

        out->x = k * v->x;
        out->y = k * v->y;
        out->z = k * v->z;
    }
}

static inline void RandomCircle(Vec3 *v)
{
    float angle = RandomUnit() * 2.0f * 3.1415927f;

    v->x = cosf(angle);
    v->z = sinf(angle);
    v->y = 0.0f;
}

static inline void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float planar;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    SinCos(angle, &sine, &cosine);
    planar = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * planar;
    out->y = sine * planar;
}

static inline void SetSegment(Segment *segment, const Vec3 *start, const Vec3 *end)
{
    Copy(&segment->start, start);
    segment->start.y += 0.5f;
    Copy(&segment->end, end);
    segment->end.y += 0.5f;
    Subtract(&segment->direction, &segment->end, &segment->start);
}

static inline void Emit(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind)
{
    func_0D4290(blend, position, velocity, size, growth, life, fade, roll, spin, color, alpha, layer, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

static inline void EmitWith(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade,
                            float roll, float spin, unsigned int color, float alpha, int layer, int kind, int a, int b)
{
    func_0D4290(blend, position, velocity, size, growth, life, fade, roll, spin, color, alpha, layer, kind, 0.0f, a, b, 0, 0xFFFFFFFF);
}

extern "C" void func_1806F8(Object *object)
{
    State *state = object->state;
    Hero *hero = state->owner;

    if (state->updated != 0)
        return;
    state->updated = 1;
    if (state->sound != 0 && hero->armor != 1 && hero->armor != 13) {
        func_073680(state->sound);
        state->sound = 0;
    }
    switch (hero->armor) {
    case 1:
    case 13:
        if (state->sound == 0)
            PlaySound(object, D_001A3B08, &state->sound);
        if (func_05D640(hero) == 0 || (hero->flags & 0x80000000000) != 0) {
            Vec4 point;
            Vec3 offset;
            Vec3 axis;
            Vec3 side;
            Vec3 direction;
            float along;
            float across;

            Scale((Vec3 *)&point, (Vec3 *)&object->matrix.right, 0.4f);
            Scale(&offset, (Vec3 *)&object->matrix.up, -0.15f);
            Add((Vec3 *)&point, (Vec3 *)&point, &offset);
            Add((Vec3 *)&point, (Vec3 *)&point, (Vec3 *)&object->matrix.position);
            Copy(&side, (Vec3 *)&object->matrix.right);
            Copy(&axis, (Vec3 *)&object->matrix.up);
            along = 1.0f;
            across = 1.0f;
            if (RandomBelow(2) == 0) {
                Negate(&direction, &axis);
                along = -1.0f;
            } else {
                Copy(&direction, &axis);
            }
            if (RandomBelow(2) == 0)
                across = -1.0f;
            Scale(&offset, along * 0.2f, &axis);
            Add((Vec3 *)&point, (Vec3 *)&point, &offset);
            Scale(&offset, RandomRange(-0.15f, 0.15f) * across, &side);
            Add((Vec3 *)&point, (Vec3 *)&point, &offset);
            if (--state->countdown == 0) {
                state->countdown = 8;
                func_0EA800((Vec3 *)&point, &direction, &D_001D93A0, D_001CBBC0);
            }
            {
                Vec4 velocity = { 0.0f };

                velocity.y = (0.05000000447034836f * STEP);
                Emit(0, &point, &velocity, 0.15f, 0.0f, 12.5002489f, 6.25012445f, -(0.10000000894069672f * STEP), -(0.6f * (1.0f / 25.0f)), 0xFF4080FF, 1.0f, 1, 0x17);
                if (hero->type == 9 || hero->type == 10 || hero->type == 11 || hero->type == 17 || hero->type == 18 || hero->type == 36
                    || RandomBelow(5) == 0) {
                    unsigned int extra = RandomBelow(10);
                    const Vec4 *drift = &velocity;

                    Emit(2, &point, drift, 0.15f, 0.0f, extra + 12.5002489f, (10.00019931793212891f / STEP), -(0.10000000894069672f * STEP), (0.15f * (1.0f / 25.0f)), 0xFF808080, 1.0f, 3, 0);
                    point.x += RandomRange(-0.05f, 0.05f);
                    point.y += RandomRange(-0.05f, 0.05f);
                    point.z += RandomRange(-0.05f, 0.05f);
                    Emit(1, &point, drift, 0.1f, 0.0f, extra + 12.5002489f, (10.00019931793212891f / STEP), (0.05000000447034836f * STEP), (0.15f * (1.0f / 25.0f)), 0x80808080, 1.0f, 1, 0);
                }
                Emit(0, &point, &D_001CCD38, 0.1f, 0.0f, 3.33339977f, 1.66669989f, -(0.3f * (1.0f / 25.0f)), -(0.3f * (1.0f / 25.0f)), 0xFF60A0FF, 1.0f, 1, 0x25);
            }
        }
        if (hero->armor != 13)
            break;
        /* armor 13 also runs the next case */
    case 2: {
        float time = func_06FB28(hero->target);

        if ((hero->type == 9 && time > 0.56666666f && time < 0.73333335f) || (hero->type == 10 && time > 0.3f && time < 0.46666667f)
            || (hero->type == 11 && time > 0.4f && time < 0.53333336f)) {
            Vec3 point;

            func_070018(object, &point, 8);
            func_18C828(&point, 1);
        }
    }
    break;
    case 4:
        if (func_189190() == 0 && (object->flags & 0x200) != 0)
            func_1891A0(object);
        func_189248();
        break;
    case 3:
        if (state->spawned == 0) {
            float time = func_06FB28(hero->target);

            if (hero->type == 11 && time > 0.4f) {
                Contact contact;
                Contact *surface = &contact;
                float depth;
                unsigned int i;

                contact.kind = 0;
                contact.object = 0;
                depth = 0.0f;
                for (i = 0; i < 8; i++) {
                    Vec3 point;
                    Vec3 circle;
                    Vec3 direction;
                    unsigned int index;

                    if (hero->type != 9)
                        index = 7 - i;
                    else
                        index = i;
                    Copy(&point, &D_001D92E0[index]);
                    RandomCircle(&circle);
                    Advance(&point, &point, &circle, 0.2f);
                    func_1044F0(&point, hero, &point);
                    point.y += 0.3f;
                    Subtract(&direction, (Vec3 *)&hero->matrix.position, &point);
                    direction.y += 4.2f;
                    GetDirection(&direction, &direction, &direction);
                    Negate(&direction, &direction);
                    if (func_01E480(0.6f, &depth, surface, &point, 0x828, 0)) {
                        Segment segment;
                        float hit;

                        point.y -= depth + 0.1f;
                        SetSegment(&segment, &point, (Vec3 *)&hero->matrix.position);
                        if (func_0F24E0(&segment, &hit) == -1)
                            func_1258C8(hero, &point, &direction, contact.kind == 2 ? contact.object : 0, i, 20.8337479f, 0.3f);
                    }
                }
                state->spawned = 1;
            }
        }
        break;
    case 8:
        if (state->spawned == 0) {
            float time = func_06FB28(hero->target);

            if (hero->type == 11 && time >= 0.4f) {
                state->spawned = 1;
                Vec4 front = func_037450(hero)->front;
                Vec4 point;

                func_070018(object, &point, 2);
                point.w = 1.0f;
                func_1789B8((0.40000003576278687f * STEP), 30.0f, object, &point, &front, 0xFB);
            }
        }
        break;
    case 6:
    case 12: {
        int ticks = (int)(object->time * 100.0f);

        object->time += 1.0f;
        if ((ticks & 0xF) == 0) {
            Vec3 point;
            Vec4 start;
            float size;
            float turn;

            func_070018(object, &point, 7);
            RandomDirection((Vec3 *)&start);
            Advance((Vec3 *)&start, &point, (Vec3 *)&start, 0.2f);
            size = RandomRange(0.02f, 0.1f);
            turn = RandomRange(-0.02f, 0.02f) * 0.5f;
            EmitWith(0, &start, &D_001CCD28, size, (0.0003f * STEP * STEP), 25.0f, 25.0f, turn * (1.0f / 25) * 60.0f, 0.0f, 0xFFF8EEC7, 1.0f, 1, 0x27, 0, 1);
        }
    }
    break;
    }
    {
        Vec3 previous;
        Vec3 points[4];
        float radius;

        Copy(&previous, &state->work.nearPoint);
        radius = func_10DAD0(&state->work, points, object);
        Subtract(&state->swing, &points[0], &previous);
        GetDirection(&state->swing, &state->swing, (Vec3 *)&D_001CCD38);
        switch (hero->type) {
        case 31:
            if (hero->action != 5)
                break;
        case 9: {
            float time = func_06FB28(hero->target);

            if (!(time > 0.56666666f && time < 0.73333335f))
                break;
        }
        case 10:
        case 11:
        case 17:
        case 18:
            func_10D5E8(&state->work, object, hero->target, points, 4, radius, D_001D93C0);
            break;
        case 19:
            func_181928(object, hero);
            break;
        }
    }
    if (state->shake != 0) {
        state->shake--;
        func_182BC0(object, &object->matrix.position, 1.0f - (float)state->shake * 0.166666672f);
    }
}
