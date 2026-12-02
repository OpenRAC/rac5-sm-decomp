/* Local USA REL link with gnu-ee-trial emits 892 of 960 bytes.
 * The first difference is +0x0.
 * Revisit stack lifetime near the random draws and final position copy.
 */
/* Initializes a particle frame and copies the supplied position. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 side, up, velocity, previous;
    char pad30[0x10];
    float phase;
    unsigned char state;
} Particle;

extern float const D_00206D88[3];
extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length2 < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(length2);
        v->x = v->x * scale;
        v->z = v->z * scale;
        v->y = v->y * scale;
    }
}

void func_183220(Particle *p, const Vec3 *position)
{
    Vec3 *velocity = &p->velocity;
    float angle;
    float c;
    float s;
    float horizontal;
    float vertical;

    p->phase = (float)rand() * (1.0f / 2147483648.0f) + 0.0f;
    velocity->z = (float)rand() * (2.0f / 2147483648.0f) - 1.0f;
    angle = (float)rand() * (6.2831854820251465f / 2147483648.0f) - 3.1415927410125732f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;

    horizontal = sqrtf(1.0f - velocity->z * velocity->z);
    vertical = s * horizontal;
    p->velocity.x = c * horizontal;
    velocity->y = vertical;

    if (0.99f <= p->velocity.y) {
        Vec3 *up = &p->up;
        float unit = (float)rand() * (1.0f / 2147483648.0f);
        angle = (unit + unit) * 3.1415927410125732f;
        p->up.x = cosf(angle);
        up->z = sinf(angle);
        up->y = 0.0f;
        Cross(&p->side, up, &p->velocity);
    } else {
        p->side.x = D_00206D88[1] * velocity->z - D_00206D88[2] * vertical;
        p->side.y = D_00206D88[2] * velocity->x - D_00206D88[0] * velocity->z;
        p->side.z = D_00206D88[0] * velocity->y - D_00206D88[1] * velocity->x;
        Normalize(&p->side);
        Cross(&p->up, &p->velocity, &p->side);
    }

    p->state = 0;
    p->previous.x = position->x;
    p->previous.y = position->y;
    p->previous.z = position->z;
}
