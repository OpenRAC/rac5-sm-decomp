/* USA LEVEL_01.REL:0x1BFAA0. 1032 of 1152 bytes, 279 differing words from +0x18 with gnu-ee-trial-divpad.
 * Recover the first beam and point lifetimes and recheck named import sites.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned int flags;
    unsigned int reserved_04;
    unsigned int start_color;
    Vec3 start;
    float start_width;
    unsigned int end_color;
    Vec3 end;
    float end_width;
} Beam;

typedef struct {
    unsigned int flags;
    unsigned int reserved_04;
    unsigned int color;
    Vec3 position;
    float size;
    float direction_x;
    float direction_y;
} Spark;

typedef struct {
    Beam *base;
    Beam *overlay;
    Spark *sparks[5];
} ShotResources;

typedef struct {
    char reserved_00[4];
    int field_04;
    char reserved_08[8];
    int field_10;
} ShotState;

typedef struct {
    char reserved_00[0x20];
    Vec3 axis;
    char reserved_2c[4];
    Vec3 position;
    char reserved_3c[0x18];
    ShotState *state;
    ShotResources *resources;
    char reserved_5c[0x14];
    float elapsed;
} Actor;

typedef struct {
    char reserved_00[0x1C];
    unsigned short beam_texture;
    char reserved_1e[0x1A];
    unsigned short spark_texture;
} ShotTextures;

extern ShotTextures D_00297DC0;
extern void *memset(void *, int, unsigned int);
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void *func_093BC8(int, int, unsigned int, int);
extern void *func_093988(int, int, unsigned int, int);
extern void func_1BFF20(Actor *);

int func_1BFAA0(Actor *actor)
{
    ShotResources *resources = actor->resources;
    ShotState *state = actor->state;
    Beam *beam;
    Spark *spark;
    Vec3 half_axis, point, step;
    float angle, cosine, sine;
    unsigned int i;

    memset(resources, 0, sizeof(*resources));
    beam = func_093BC8(3, 1, D_00297DC0.beam_texture, 1);
    resources->base = beam;
    if (beam == 0)
        goto failed;

    beam->flags = 0;
    beam->start_color = -1u;
    beam->end_color = -1u;
    beam->end_width = 0.05f;
    beam->start_width = 0.05f;
    half_axis.x = actor->axis.x * 0.5f;
    half_axis.y = actor->axis.y * 0.5f;
    half_axis.z = actor->axis.z * 0.5f;
    beam->start.x = actor->position.x + half_axis.x;
    beam->start.y = actor->position.y + half_axis.y;
    beam->start.z = actor->position.z + half_axis.z;
    beam->end.x = actor->position.x + -half_axis.x;
    beam->end.y = actor->position.y + -half_axis.y;
    beam->end.z = actor->position.z + -half_axis.z;

    point.x = actor->position.x + actor->axis.x * -0.5f;
    point.y = actor->position.y + actor->axis.y * -0.5f;
    point.z = actor->position.z + actor->axis.z * -0.5f;
    step.x = actor->axis.x * 0.2f;
    step.y = actor->axis.y * 0.2f;
    step.z = actor->axis.z * 0.2f;
    for (i = 0; i < 5; ++i) {
        spark = func_093988(0, 1, D_00297DC0.spark_texture, 1);
        resources->sparks[i] = spark;
        if (spark == 0)
            goto failed;

        spark->flags = 0;
        spark->size = 0.4f;
        spark->color = 0x55FF0000u;
        angle = ((float)rand() * 4.656612873077393e-10f) * 6.28318548f - 3.14159274f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f)
            sine = -sine;
        spark->direction_x = sine;
        spark->direction_y = cosine;
        spark->position.x = point.x;
        spark->position.y = point.y;
        spark->position.z = point.z;
        point.x += step.x;
        point.y += step.y;
        point.z += step.z;
    }

    beam = func_093BC8(3, 1, D_00297DC0.beam_texture, 1);
    resources->overlay = beam;
    if (beam == 0)
        goto failed;

    beam->flags = 0;
    beam->start_color = -1u;
    beam->end_color = -1u;
    beam->end_width = 0.2f;
    beam->start_width = 0.2f;
    half_axis.x = actor->axis.x * 0.5f;
    half_axis.y = actor->axis.y * 0.5f;
    half_axis.z = actor->axis.z * 0.5f;
    beam->start.x = actor->position.x + half_axis.x;
    beam->start.y = actor->position.y + half_axis.y;
    beam->start.z = actor->position.z + half_axis.z;
    beam->end.x = beam->start.x + actor->axis.x * -0.7f;
    beam->end.y = beam->start.y + actor->axis.y * -0.7f;
    beam->end.z = beam->start.z + actor->axis.z * -0.7f;

    state->field_10 = 0;
    actor->elapsed = 0.0f;
    state->field_04 = 0;
    return 1;

failed:
    func_1BFF20(actor);
    return 0;
}
