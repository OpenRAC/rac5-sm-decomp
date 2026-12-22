/* RAC5 role
 * Symbol: func_011ED0
 * Name: KickCamerasFromPoint
 * Kind: descriptive
 * Subsystem: Camera / Shake
 * Confidence: high
 * Behavior: For each of the two cameras it selects the camera and takes the
 *   vector from the given point to its position. When the squared distance is
 *   below the outer limit it adds two vectors to the offset of that camera: a
 *   push away from the point with the given force, straight up when the camera
 *   is on the point, and a random direction with a random strength between two
 *   limits. Both fade between the inner and the outer limit, and the faded
 *   force carries over to the second camera.
 * Evidence: LEVEL_01 0x011EF0 adds the shake sources to the same two offset
 *   vectors at D_001CF588 with the same steps. func_000BF0 selects a camera,
 *   func_000DD0 returns it and func_1012D0 builds a direction from two random
 *   values.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x011ED0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x011ED0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Camera;

extern Vec3 D_001CF588[2];

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_000BF0(unsigned int index);
extern Camera *func_000DD0(void);
extern void func_1012D0(Vec3 *out, float angle, float height);

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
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
    func_1012D0(out, seed, fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f));
}

void func_011ED0(Vec3 *origin, float inner, float outer, float force, float low, float high)
{
    unsigned int i;
    Camera *camera;
    Vec3 delta;
    Vec3 push;
    Vec3 direction;
    Vec3 shake;
    float distance;
    float amount;
    float fade;

    for (i = 0; i < 2; i++) {
        func_000BF0(i);
        camera = func_000DD0();
        if (camera != 0) {
            Subtract(&delta, &camera->position, origin);
            distance = LengthSquared(&delta);
            if (distance < outer) {
                amount = RandomRange(low, high);
                if (inner < distance) {
                    fade = 1.0f - (distance - inner) / (outer - inner);
                    force *= fade;
                    amount *= fade;
                }
                if (distance < 1.0000001e-06f)
                    Set(&push, 0.0f, force, 0.0f);
                else
                    Scale(&push, force * (1.0f / sqrtf(distance)), &delta);
                RandomDirection(&direction);
                Scale(&shake, amount, &direction);
                Accumulate(&D_001CF588[i], &push);
                Accumulate(&D_001CF588[i], &shake);
            }
        }
    }
}
