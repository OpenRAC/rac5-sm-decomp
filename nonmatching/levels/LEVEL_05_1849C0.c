/* Local USA REL link with gnu-ee-trial-divpad emits 1044 of 1084 bytes.
 * The first difference is +0x0.
 * Revisit the first random coefficients and the vector normalization schedule.
 */
/* Steers one particle and advances its position. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 side, up, direction, position, target;
    float turnTime;
} Particle;

extern float sqrtf(float);
extern int rand(void);
extern const Vec3 D_00206D88;

static __inline__ void Normalize(Vec3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_1849C0(Particle *p)
{
    Vec3 *dir = &p->direction;
    Vec3 *target = &p->target;
    float a, b;

    if (p->turnTime <= 0.0f) {
        a = (float)rand() * (1.0f / 2147483648.0f) - 0.5f;
        b = (float)rand() * (1.0f / 2147483648.0f) - 0.5f;
        /* The x component uses the first random value for both axes. */
        target->x = dir->x + p->side.x * a + p->up.x * a;
        target->y = dir->y + p->side.y * a + p->up.y * b;
        target->z = dir->z + p->side.z * a + p->up.z * b;
        Normalize(target);
        p->turnTime = (float)rand() * (1.0f / 2147483648.0f) * 0.3f + 0.0f;
    }

    dir->x = dir->x + target->x;
    p->turnTime = p->turnTime - 0.03333333507180214f;
    dir->y = dir->y + target->y;
    dir->z = dir->z + target->z;
    dir->x = (target->x - dir->x) * 0.10000000894069672f + dir->x;
    dir->y = (target->y - dir->y) * 0.10000000894069672f + dir->y;
    dir->z = (target->z - dir->z) * 0.10000000894069672f + dir->z;
    Normalize(dir);
    Cross(&p->side, &D_00206D88, dir);
    Normalize(&p->side);
    Cross(&p->up, dir, &p->side);

    p->position.x = p->position.x + dir->x * 0.15f;
    p->position.y = p->position.y + dir->y * 0.15f;
    p->position.z = p->position.z + dir->z * 0.15f;
}
