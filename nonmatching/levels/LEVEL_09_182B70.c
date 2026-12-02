/* USA LEVEL_09:182B70, measured with gnu-ee-trial-divpad.
 * Linked 704/720 bytes; 176 differing words at fixed offsets, first word at +0x0.
 * Reopen with evidence for the spark direction vector lifetime across the two square-root paths.
 */

/* USA LEVEL_09.REL:0x182B70. Initializes the Lvl09Spark path and its cached effect. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} PathPoint;

typedef struct {
    unsigned char unknown_00[4];
    PathPoint *points;
    unsigned char unknown_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    unsigned char lifetime;
    unsigned char unknown_05[3];
    float speed;
    unsigned char adjust_height;
    unsigned char initial_point;
} Parameters;

typedef struct {
    float scale;
    Vec3 next;
    float ground_offset;
    float timer;
    unsigned char index;
    unsigned char active;
    unsigned char field_1A;
} SparkState;

typedef struct {
    unsigned char unknown_00[0x20];
    Vec3 forward;
    unsigned char unknown_2C[4];
    PathPoint position;
    unsigned char unknown_40[0x14];
    Parameters *parameters;
    SparkState *state;
    unsigned char unknown_5C[0x1A];
    unsigned char lifetime;
} Actor;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    unsigned char unknown_0E[0x12];
} Hit;

typedef struct Particle Particle;
typedef struct ParticleList ParticleList;

extern float sqrtf(float);
extern int func_01F960(PathPoint *, Hit *, PathPoint *, int, int, float);
extern void func_0930A0(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_093278(const void *);
extern int func_183588(Particle *, int, ParticleList *);
extern int D_001F254C;
extern unsigned int D_001F2550;
extern unsigned int D_0027F55C;

static __inline__ float length_squared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int func_182B70(Actor *actor)
{
    Parameters *p = actor->parameters;
    SparkState *state = actor->state;
    Path *path = p->path;
    Vec3 *current, *next;
    union {
        unsigned int key[4];
        Hit hit;
    } scratch;
    PathPoint ground;
    unsigned int index;
    float squared, inverse;

    if (path == 0)
        return 0;

    state->index = p->initial_point;
    index = state->index + 1;
    current = &path->points[state->index].xyz;
    if (index >= path->count)
        index = 0;
    next = &path->points[index].xyz;

    actor->position.xyz.x = current->x;
    actor->position.xyz.y = current->y;
    actor->position.xyz.z = current->z;
    state->next.x = next->x - current->x;
    state->next.y = next->y - current->y;
    state->next.z = next->z - current->z;
    squared = length_squared(&state->next);
    if (!(squared < 2.3841858e-7f)) {
        inverse = 1.0f / sqrtf(squared);
        state->next.x *= inverse;
        state->next.y *= inverse;
        state->next.z *= inverse;
    }
    state->next.x += current->x;
    state->next.y += current->y;
    state->next.z += current->z;

    state->scale = sqrtf(length_squared(&actor->forward));
    actor->lifetime = p->lifetime;
    p->speed *= 0.033333335f;
    if (p->adjust_height != 0) {
        if (!func_01F960(&ground, &scratch.hit, &actor->position, 0, 0, 10.0f))
            return 0;
        state->ground_offset = actor->position.xyz.y - ground.xyz.x + 0.1f;
    }

    state->field_1A = 0;
    state->active = 1;
    if (D_001F254C == 0) {
        D_001F2550 = (D_001F2550 & 0xF800FFFF) | (D_0027F55C << 16);
        func_0930A0(scratch.key, D_001F2550, (unsigned int)func_183588, 16, 0, -1, 0);
        D_001F254C = func_093278(scratch.key);
    }
    state->timer = 0.0f;
    return 1;
}
