/* RAC5 role
 * Symbol: func_011D08
 * Name: UpdateCameraShake
 * Kind: descriptive
 * Subsystem: Camera / Shake
 * Confidence: high
 * Behavior: For each of the two cameras that is active, selects it and
 *   visits every shake source of the pool. A source closer than its outer
 *   radius adds a random direction, scaled by a random amount between its two
 *   limits and faded between the inner and outer radius, to that camera's
 *   offset. Every source's strength then changes by its rate, and a source
 *   that reaches 0 is replaced by the last one before the count is stored.
 * Evidence: func_000E08 is CAMERA_SetCurrentCamera, the pool D_00249D70
 *   holds two offset vectors and up to eight 36-byte sources, and func_12D7D0
 *   builds a direction from two random values.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x011D08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x011D08 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float inner_radius;
    float outer_radius;
    float low;
    float high;
    float strength;
    float rate;
} ShakeSource;

typedef struct {
    char pad_00[0x18];
    Vec3 offset[2];
    char pad_30[0x10];
    ShakeSource source[8];
    int count;
} ShakePool;

extern ShakePool D_00249D70;
extern int rand(void);
extern float fabsf(float x);
extern unsigned char func_000E58(int index);
extern void func_000E08(unsigned int index);
extern char *func_000FE0(void);
extern void func_12D7D0(Vec3 *out, float angle, float height);

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *d, float scale, Vec3 *s)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static __inline__ void Accumulate(Vec3 *d, Vec3 *s)
{
    d->x = d->x + s->x;
    d->y = d->y + s->y;
    d->z = d->z + s->z;
}

static __inline__ float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float RandomRange(float low, float high)
{
    float range;

    range = high - low;
    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float seed;
    float quotient;

    seed = (float)rand();
    quotient = (float)(int)(seed * 7.826379260222893e-06f);
    func_12D7D0(out, seed, fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f));
}

static __inline__ void AgeSources(void)
{
    ShakeSource *source;
    ShakeSource *end;

    source = D_00249D70.source;
    end = source + D_00249D70.count;
    while (source != end) {
        source->strength += source->rate;
        if (source->strength <= 0.0f) {
            end--;
            *source = *end;
        } else {
            source++;
        }
    }
    D_00249D70.count = end - D_00249D70.source;
}

void func_011D08(void)
{
    unsigned int i;
    char *camera;
    ShakeSource *source;
    ShakeSource *end;
    Vec3 delta;
    Vec3 direction;
    Vec3 push;
    float distance;
    float amount;
    float inner;
    float outer;
    float low;
    float high;
    float square;

    for (i = 0; i < 2; i++) {
        if (!func_000E58(i))
            continue;
        func_000E08(i);
        camera = func_000FE0();
        if (camera == 0)
            continue;
        source = D_00249D70.source;
        end = source + D_00249D70.count;
        for (; source != end; source++) {
            Subtract(&delta, (Vec3 *)(camera + 0x30), &source->pos);
            square = source->strength * source->strength;
            inner = source->inner_radius;
            outer = source->outer_radius;
            low = square * source->low;
            high = square * source->high;
            distance = LengthSquared(&delta);
            if (distance < outer) {
                amount = RandomRange(low, high);
                if (inner < distance)
                    amount *= 1.0f - (distance - inner) / (outer - inner);
                RandomDirection(&direction);
                Scale(&push, amount, &direction);
                Accumulate(&D_00249D70.offset[i], &push);
            }
        }
    }
    AgeSources();
}
