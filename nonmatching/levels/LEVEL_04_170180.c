/* USA LEVEL_04.REL:170180. Applies a surface response to actor motion, with a random tangent component.
 * Measured with gnu-ee-trial-divpad and gnu-ee-trial.
 * LEVEL_04.REL:170180: 924/916 linked bytes,
 * 116 differing words, first difference +0x68.
 * LEVEL_08.REL:17B528: 924/916 linked bytes,
 * 116 differing words, first difference +0x68.
 * Reopen when the following can be tested. Recover the original live range
 * around the first sqrtf and identify the common motion member type for the
 * +0x58 and +0x54 forms.
 */

struct Vector3 {
    float x, y, z;
};

struct Motion {
    struct Vector3 velocity;
    float spin;
};

struct Obj170518 {
    char pad00[0x30];
    float pos30[3];
    char pad3c[0x1c];
    struct Motion *motion;
};

extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);

static __inline__ float Dot(const struct Vector3 *a, const struct Vector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(struct Vector3 *v, const struct Vector3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

static __inline__ void Scale(struct Vector3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;
    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

int func_170180(struct Obj170518 *o, float *hit, float *position, const struct Vector3 *normal)
{
    struct Motion *motion = o->motion;
    struct Vector3 *velocity = &motion->velocity;
    struct Vector3 tangent;
    float impact, speed, tangentLengthSquared, perturbation, spread;

    (void)hit;
    (void)position;
    impact = -Dot(normal, velocity);
    if (impact < 0.0f)
        return 0;
    if (0.7f <= normal->y && velocity->y < 0.0f &&
        (-0.0400000028312206268310546875f <= velocity->y || -0.0400000028312206268310546875f <= impact * 0.5f) &&
        velocity->x * velocity->x + velocity->z * velocity->z < 1.5625f)
        return 1;

    AddScaled(velocity, normal, impact);
    Scale(velocity, 0.95f);
    tangent.x = normal->y * velocity->z - normal->z * velocity->y;
    tangent.y = normal->z * velocity->x - normal->x * velocity->z;
    tangent.z = normal->x * velocity->y - normal->y * velocity->x;
    speed = sqrtf(Dot(velocity, velocity));
    tangentLengthSquared = Dot(&tangent, &tangent);
    if (9.99999943962492920912371441308427e-11f < tangentLengthSquared) {
        Scale(&tangent, 1.0f / sqrtf(tangentLengthSquared));
        perturbation = RandRange(-0.8f, 0.8f);
        spread = speed * perturbation;
        Scale(velocity, 1.0f - fabsf(perturbation));
        AddScaled(velocity, &tangent, spread);
    } else {
        motion->spin = 0.0f;
    }
    AddScaled(velocity, normal, impact * 0.5f);
    return 0;
}
