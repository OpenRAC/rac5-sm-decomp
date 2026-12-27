/* RAC5 role
 * Symbol: func_1B0FF0
 * Name: TorsoRocket::update
 * Kind: inferred
 * Subsystem: Mobys / Torso rocket
 * Confidence: high
 * Behavior: Update of a rocket in flight. It starts the engine sound once,
 *   and in its first frame the trail effect and a ray forward that sets how
 *   far the rocket may fly. After that it moves forward each frame with a
 *   speed that depends on the difficulty, while its glow shrinks along a
 *   smooth curve. When it reaches its limit, comes near the player or touches
 *   something, it damages every object inside the blast radius through the
 *   class callback and the player if the way to him is free, and is then
 *   removed, with an explosion unless a hit was answered with 4. The glow is
 *   drawn every second frame.
 * Evidence: The class callback list names this address TorsoRocket::update.
 *   func_1B1660 is the hit test, func_1B1780 the explosion effect, func_076268
 *   removes an object, func_0383B8 damages the player and func_01ABE8 collects
 *   objects around a point. D_00208C80 is the tuning table indexed by level
 *   and difficulty; the meaning of the class id 0xE1FB4893 and of the answer 4
 *   is not known.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1B24F0
 */

/* LEVEL_06.REL:0x1B24F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 from;
    Vec3 to;
    Vec3 delta;
} Segment;

typedef struct {
    Vec3 normal;
    int part;
    int kind;
    char pad14[0x20 - 0x14];
} Contact;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    float value;
    float step;
} Timer;

typedef union {
    Contact contact;
    struct {
        Vec4 offset;
        Vec4 direction;
    } path;
} Work;

typedef struct {
    float limit;
    char pad04[4];
    float size;
    Timer timer;
    char *link;
    void *voice;
} Rocket;

typedef struct Object Object;

typedef struct {
    char pad00[0x20];
    int (*damage)(Object *object, float amount, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Object *source);
    unsigned int id;
} ObjectClass;

struct Object {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    ObjectClass *object_class;
    char pad44;
    unsigned char state;
    char pad46[0x54 - 0x46];
    Rocket *rocket;
    char pad58[0x70 - 0x58];
    float age;
};

typedef struct {
    char pad00[0x20];
    float values_20[1][4][4];
} Tuning;

extern Sound *D_001F7E3C;
extern int D_001E2EB8;
extern Vec3 D_00206CE8;
extern Tuning D_00208C80;
extern int D_00209670;

extern int rand(void);
extern int func_026840(void);
extern void func_07A5B0(Object *object, Sound *sound, void **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch,
                        float near, float far);
extern void func_0D6A20(int kind, const Vec3 *position, unsigned int color, int a3, int a4, int a5, unsigned int a6, float a, float b, float c);
extern void func_16E288(char *object, int mask, int bits);
extern int func_01F4E0(float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, float distance, unsigned int filter_mask,
                       unsigned int filter_value, unsigned int reject_flags);
extern int func_1B1660(Object *object);
extern unsigned int func_01ABE8(Object **list, int capacity, const Vec3 *position, float radius, int include, int exclude, int kinds, int shape);
extern void func_018B30(Vec4 *position);
extern int func_01FA58(Segment *segment, float *distance, Contact *contact);
extern int func_0383B8(float damage, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Object *source);
extern void func_1B1780(Object *object);
extern void func_076268(Object *object, int notify);
extern float func_0252D8(void);
extern void func_0D5B28(int kind, const Vec3 *position, const Vec3 *direction, unsigned int color, unsigned int alternate_color, float a, float b,
                        float c, float d, float e, Object *owner, int mode, int tag);

static __inline__ void PlaySound(Object *object, Sound *sound, void **voice)
{
    if (sound != 0)
        func_07A5B0(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void StartTimer(Timer *timer, float step)
{
    timer->value = 0.0f;
    timer->step = step;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float GetTuning(int column)
{
    return D_00208C80.values_20[D_00209670 - 1][func_026840()][column];
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ float SmoothStep(float time)
{
    return time * time * -2.0f * time + time * time * 3.0f;
}

static __inline__ float Ease(float time)
{
    float share;

    if (time <= 9.999999747378752e-05f)
        return 0.75f;
    if (time >= 0.9990000128746033f)
        return 0.30000001192092896f;
    share = SmoothStep(time);
    time = share * (0.30000001192092896f - 0.75f) + 0.75f;
    return time;
}

static __inline__ void GetBlastRadius(float *radius)
{
    if (D_00209670 == 6)
        *radius = 1.5f;
    else
        *radius = 2.0f;
}

void func_1B0FF0(Object *object)
{
    Rocket *rocket = object->rocket;
    Work work;

    if (rocket->voice == 0)
        PlaySound(object, D_001F7E3C, &rocket->voice);
    if (object->state == 0) {
        float distance;

        object->age = 0.0f;
        object->state = 1;
        StartTimer(&rocket->timer, 0.0479990467f);
        func_0D6A20(2, (Vec3 *)&object->position, 0xFFFFFFFF, 0, 7, 0, 0xFFFFFFFF, 1.0f, rocket->timer.value, (0.3333333432674408f * STEP));
        func_16E288(rocket->link, -1, 8);
        if (func_01F4E0(&distance, &work.contact, (Vec3 *)&object->position, (Vec3 *)&object->forward, 40.0f, 0x28, 0, 0))
            rocket->limit = distance;
        else
            rocket->limit = 40.0f;
        func_16E288(rocket->link, ~8, 0);
    } else if (object->state == 1) {
        float speed;

        object->age += (0.5f * STEP);
        if (func_1B1660(object)) {
            Object *list[0x20];
            Vec4 player;
            Segment segment;
            float radius;
            unsigned int count;
            unsigned int i;
            int alive;

            func_16E288(rocket->link, -1, 8);
            GetBlastRadius(&radius);
            count = func_01ABE8(list, 0x20, (Vec3 *)&object->position, radius, 0x129, 0x101, 0xFFFF, 1);
            func_16E288(rocket->link, ~8, 0);
            alive = 1;
            for (i = 0; i < count; i++) {
                Object *target = list[i];

                Subtract((Vec3 *)&work.path.offset, (Vec3 *)&target->position, (Vec3 *)&object->position);
                if (target->object_class->damage != 0) {
                    float amount = GetTuning(2);

                    if (target->object_class->id == 0xE1FB4893)
                        amount = 2.0f;
                    if (target->object_class->damage(target, amount, 1, 1, (Vec3 *)&object->position, (Vec3 *)&work.path.offset, object) == 4)
                        alive = 0;
                }
            }
            func_018B30(&player);
            Subtract((Vec3 *)&work.path.offset, (Vec3 *)&player, (Vec3 *)&object->position);
            if (Dot((Vec3 *)&work.path.offset, (Vec3 *)&work.path.offset) <= radius * radius + 1.0f) {
                Copy(&segment.from, (Vec3 *)&object->position);
                segment.from.y += 0.5f;
                Copy(&segment.to, (Vec3 *)&player);
                segment.to.y += 0.5f;
                Subtract(&segment.delta, &segment.to, &segment.from);
                if (func_01FA58(&segment, 0, 0)) {
                    if (func_0383B8(GetTuning(2), 1, 2, (Vec3 *)&object->position, (Vec3 *)&work.path.offset, object) == 4)
                        alive = 0;
                }
            }
            if (alive)
                func_1B1780(object);
            func_076268(object, 1);
        }
        speed = func_0252D8() * (0.5f * STEP);
        Scale((Vec3 *)&work.path.offset, (Vec3 *)&object->forward, speed);
        Add((Vec3 *)&object->position, (Vec3 *)&work.path.offset);
        if (rocket->timer.value <= 1.0f) {
            rocket->timer.value += rocket->timer.step;
            rocket->size = Ease(rocket->timer.value);
        }
    }
    if (!(D_001E2EB8 & 1)) {
        float spin;

        work.path.offset.x = D_00206CE8.x;
        work.path.offset.y = D_00206CE8.y;
        work.path.offset.z = D_00206CE8.z - 0.30000001192092896f;
        work.path.direction.x = D_00206CE8.x;
        work.path.direction.y = D_00206CE8.y;
        work.path.direction.z = -1.0f;
        spin = RandomRange(0.0f, 0.20000000298023224f);
        func_0D5B28(3, (Vec3 *)&work.path.offset, (Vec3 *)&work.path.direction, 0xFF204080, 0xFF204080, 0.05000000074505806f, rocket->size, 0.25f,
                    0.014999999664723873f, spin, object, 1, 9);
    }
}
