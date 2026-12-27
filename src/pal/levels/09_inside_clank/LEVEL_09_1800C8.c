/* RAC5 role
 * Symbol: func_1800C8
 * Name: Lvl09HeartPulse::update
 * Kind: inferred
 * Subsystem: Mobys / Heart pulse
 * Confidence: high
 * Behavior: Update of a heart pulse, a flat ring that spreads over the
 *   ground. In its first frame it sets up nineteen ribbons. After that the
 *   ring grows by 0.3 per frame; a player who stands on the outer two units of
 *   the ring and not higher than 0.45 is damaged, and so is the target
 *   returned by func_019710 when a player flag is not set. The ring is removed
 *   after its life time. It is drawn as nineteen ribbon segments around a
 *   circle of twenty directions, whose height waves with a sine and with eight
 *   amplitudes that change at random between one and three.
 * Evidence: The class callback list names this address
 *   Lvl09HeartPulse::update. func_038170 damages the player, func_0198A0
 *   forwards the same damage to the object of the global manager, func_079108
 *   removes an object and func_0E92B8 extends a ribbon. LEVEL_09_1807B8 fills
 *   D_0037E2E8 with twenty sine and cosine pairs. The meaning of the player
 *   flag at 0x960 is not known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x181528
 */

/* LEVEL_09.REL:0x181528 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, z;
} Point2;

typedef struct {
    Vec3 position;
    Vec3 direction;
    float width;
    float time;
} Point;

typedef struct {
    char pad00[0x1C];
} Ribbon;

typedef struct {
    float radius;
    float phase;
    Ribbon ribbons[19];
    float heights[8];
    float factors[8];
    float life;
} Pulse;

typedef struct {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    char pad40[0x45 - 0x40];
    unsigned char state;
    char pad46[0x58 - 0x46];
    Pulse *pulse;
    char pad5C[0x70 - 0x5C];
    float timer;
} Object;

typedef struct {
    char pad000[0x30];
    Vec4 position;
    char pad040[0x960 - 0x40];
    long flags;
} Player;

typedef struct {
    char pad00[0x20];
    float values_20[1][4][4];
} Tuning;

extern Player D_0021C8C0;
extern Tuning D_00203A00;
extern int D_002043F0;
extern void *D_001F2504;
extern float D_001F24E0;
extern Point2 D_0037E2E8[20];

extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_0E9038(Ribbon *ribbon, void *material, float *settings);
extern int func_027298(void);
extern int func_038170(float damage, int element, int hit_class, const Vec4 *point, const Vec4 *direction, void *source);
extern void func_019710(Vec4 *position);
extern int func_0198A0(float damage, float raise, int element, int hit_class, const Vec4 *point, const Vec4 *direction, void *source);
extern void func_079108(Object *object, int notify);
extern unsigned int func_1D50E0(float value) __attribute__((const));
extern void func_0E92B8(Ribbon *ribbon, const Point *point, int split, float distance);

static __inline__ void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float GetTuning(int column)
{
    return D_00203A00.values_20[D_002043F0 - 1][func_027298()][column];
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ Player *GetPlayer(void)
{
    return &D_0021C8C0;
}

static __inline__ float FlatDistance(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ int IsOnRing(const Object *object, const Pulse *pulse, const Vec4 *position)
{
    float distance = FlatDistance(position, &object->position);

    if (distance <= pulse->radius * pulse->radius && (pulse->radius - 2.0f) * (pulse->radius - 2.0f) <= distance &&
        fabsf(position->y - object->position.y) < 0.44999998807907104f)
        return 1;
    return 0;
}

static __inline__ void GetRingPoint(Vec3 *out, const Vec4 *center, const Point2 *unit, float radius)
{
    out->x = center->x + unit->x * radius;
    out->z = center->z + unit->z * radius;
}

static __inline__ void Copy3(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Subtract3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled3(Vec3 *out, const Vec3 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static __inline__ void Scale3(Vec3 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

static __inline__ float Wave(float share, float angle, float phase)
{
    return sinf(share * angle + phase);
}

void func_1800C8(Object *object)
{
    Pulse *pulse = object->pulse;

    if (object->state == 0) {
        unsigned int i;

        for (i = 0; i < 19; i++)
            func_0E9038(&pulse->ribbons[i], D_001F2504, &D_001F24E0);
        object->timer = 0.0f;
        object->state++;
    } else {
        Player *player = GetPlayer();
        Vec4 position;
        Vec4 from;
        Point point;
        Vec4 to;
        unsigned char hit;
        float scale;
        unsigned int i;
        unsigned int j;
        unsigned int step;

        pulse->radius += 0.36f;
        Copy(&position, &player->position);
        position.y += 0.6299999952316284f;
        hit = IsOnRing(object, pulse, &position);
        if (hit)
            func_038170(GetTuning(2), 0, 2, &object->position, &object->forward, object);
        if (!(player->flags & 0x40000000000)) {
            func_019710(&position);
            position.y += 0.6299999952316284f;
            hit = IsOnRing(object, pulse, &position);
            if (hit)
                func_0198A0(GetTuning(2), 0.0f, 0, 2, &object->position, &object->forward, object);
        }
        pulse->life -= (1.0f / 25.0f);
        if (pulse->life <= 0.0f) {
            func_079108(object, 1);
            return;
        }
        object->timer += (1.0f / 25.0f);
        if (object->timer >= 0.75f) {
            for (i = 0; i < 8; i++)
                pulse->factors[i] = RandomRange(0.9300000071525574f, 0.14000004529953003f);
            object->timer = 0.0f;
        }
        pulse->phase += (0.20000001788139343f * STEP);
        GetRingPoint((Vec3 *)&from, &object->position, &D_0037E2E8[0], pulse->radius);
        from.y = object->position.y;
        scale = 0.0f;
        point.width = pulse->radius;
        point.time = 0.0f;
        for (j = 0; j < 8; j++) {
            float high = 3.0f;
            float low = 1.0f;

            pulse->heights[j] *= pulse->factors[j];
            if (pulse->heights[j] > high) {
                pulse->factors[j] = 2.0f - pulse->factors[j];
                pulse->heights[j] = high;
            } else if (pulse->heights[j] < low) {
                pulse->factors[j] = 2.0f - pulse->factors[j];
                pulse->heights[j] = low;
            }
        }
        for (step = 1; step < 20; step++) {
            unsigned int index = func_1D50E0(step * 0.4000000059604645f);
            float height = Wave(step * 0.05000000074505806f, 31.41592788696289f, pulse->phase) * pulse->heights[index] * 0.20000000298023224f;

            point.position.y = height + object->position.y;
            GetRingPoint(&point.position, &object->position, &D_0037E2E8[step], pulse->radius);
            Copy3((Vec3 *)&to, &point.position);
            Subtract3(&point.direction, (Vec3 *)&from, (Vec3 *)&to);
            AddScaled3(&point.position, &point.direction, 0.5f);
            if (step == 1)
                scale = 1.0f / sqrtf(point.direction.x * point.direction.x + point.direction.z * point.direction.z);
            Scale3(&point.direction, scale);
            func_0E92B8(&pulse->ribbons[step - 1], &point, 0, fabsf(object->position.y - point.position.y) * 0.10000000149011612f);
            Copy3((Vec3 *)&from, (Vec3 *)&to);
        }
    }
}
