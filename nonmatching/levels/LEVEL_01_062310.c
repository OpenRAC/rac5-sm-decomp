/* USA LEVEL_01.REL [0x062310, 0x0627D4).
 * pinned/gnu-ee-trial. Linked body 1128 B, retail body 1220 B.
 * 303 differing words, first difference +0x0.
 * -quiet -O2 -G0. 15 reviewed placements.
 * Recover the register lifetimes, original repeated loads and FPR save ordering around
 * the vector transforms and both square-root paths.
 */
typedef struct {
    float start, current;
    int flags;
    float step, factor, limit;
} Interpolator;

struct CameraNode {
    char pad_00[8];
    float intensity;
};

struct CameraObject {
    char pad_00[0x48];
    struct CameraNode *node;
};

struct Player {
    float right[3];
    char pad_0c[4];
    float up[3];
    char pad_1c[4];
    float forward[3];
    char pad_2c[4];
    float position[3];
    char pad_3c[0xcc];
    unsigned char state;
    char pad_109[0xab];
    float direction[3];
    char pad_1c0[0x1ac];
    int timer;
    char pad_370[0x22c];
    struct CameraObject *camera;
};

struct Target {
    char pad_00[0x30];
    float position[3];
};

struct CameraState {
    char pad_00[0x20];
    float start[3];
    char pad_2c[4];
    float destination[3];
    char pad_3c[4];
    float direction[3];
    char pad_4c[4];
    Interpolator first;
    Interpolator second;
    char pad_80[0xb4];
    float step;
    char pad_138[0x24];
    float extent[2];
    char pad_164[0x52];
    unsigned char active;
};

extern struct CameraState D_00238F78;
extern struct Target D_00217DC0;
extern float D_00217E88[3];

extern void func_061858(struct Player *, unsigned char, unsigned char);
extern void func_03BE20(void *);
extern char *func_0011D8(void);
extern int rand(void);
extern float sqrtf(float);
extern void func_124208(float *, float *, float *, float);
extern void func_013680(Interpolator *, float, float, float, float);
extern void func_07CD28(struct CameraObject *, unsigned int, float, int, int, float);
extern void func_0EF930(unsigned int, float *);

void func_062310(struct Player *player)
{
    struct CameraState *state = &D_00238F78;
    struct Target *target;
    float *direction = player->direction;
    float *up = player->up;
    float *right = player->right;
    float angle;
    float sign;
    float length_squared;
    float scale;

    func_061858(player, player->state, 5);
    state->step = 0.050000004470348358f;
    state->active = 1;
    func_03BE20(player);
    if (func_0011D8())
        target = (struct Target *)func_0011D8();
    else
        target = &D_00217DC0;
    direction[0] = target->position[0] - player->position[0];
    direction[1] = target->position[1] - player->position[1];
    direction[2] = target->position[2] - player->position[2];
    direction[1] = 0.0f;
    angle = (float)rand() * 4.656612873077392578125e-10f * 0.17453292012214660645f;
    sign = (float)(rand() % 2);
    angle = (angle + 0.08726646751165390015f) * (sign + sign - 1.0f);
    func_124208(direction, direction, D_00217E88, angle);
    func_013680(&state->first, 0.0f, 0.15f, 0.2f, 100000.0f);
    func_013680(&state->second, 0.0f, 0.15f, 0.2f, 100000.0f);

    direction[1] = 0.0f;
    length_squared = direction[0] * direction[0] + direction[1] * direction[1]
                     + direction[2] * direction[2];
    if (!(length_squared < 2.384185791015625e-7f)) {
        scale = 0.025000002235174179f / sqrtf(length_squared);
        direction[0] *= scale;
        direction[1] *= scale;
        direction[2] *= scale;
    }
    state->direction[0] = direction[0];
    state->direction[1] = direction[1];
    state->direction[2] = direction[2];
    state->extent[0] = 160.0031890869140625f;
    state->extent[1] = 160.0031890869140625f;
    state->start[0] = player->position[0];
    state->start[1] = player->position[1];
    state->first.start = 0.0f;
    state->start[2] = player->position[2];

    up[0] = D_00217E88[0];
    up[1] = D_00217E88[1];
    up[2] = D_00217E88[2];
    right[0] = up[1] * direction[2] - up[2] * direction[1];
    right[1] = up[2] * direction[0] - up[0] * direction[2];
    right[2] = up[0] * direction[1] - up[1] * direction[0];
    length_squared = right[0] * right[0] + right[1] * right[1] + right[2] * right[2];
    if (!(length_squared < 2.384185791015625e-7f)) {
        scale = 1.0f / sqrtf(length_squared);
        right[0] *= scale;
        right[2] *= scale;
        right[1] *= scale;
    }
    player->forward[0] = right[1] * up[2] - right[2] * up[1];
    player->forward[1] = right[2] * up[0] - right[0] * up[2];
    player->forward[2] = right[0] * up[1] - right[1] * up[0];

    state->destination[0] = player->position[0];
    state->destination[1] = player->position[1];
    state->destination[2] = player->position[2];
    player->timer = 50;
    func_07CD28(player->camera, 50, 0.1f, 0, 1, 0.0f);
    player->camera->node->intensity = 0.5f;
    func_0EF930(0, player->position);
}
