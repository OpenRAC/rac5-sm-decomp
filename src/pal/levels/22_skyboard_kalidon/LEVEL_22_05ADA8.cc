/* RAC5 role
 * Symbol: func_05ADA8
 * Name: UpdateLaunchedPlayer
 * Kind: descriptive
 * Subsystem: Hero / States
 * Confidence: medium
 * Behavior: Updates the player while the launch record D_0018ADB0 is active,
 *   by the phase in the player record. In phase 1 it waits 33 frames and then
 *   blends position and rotation to the holder in 8 frames. In phase 2 it
 *   moves him by the stored step, in phase 3 he also falls and the ground is
 *   probed. In phase 6 a spring sets the speed at which he slides down until
 *   the ground is reached. Phases 4, 5 and 7 wait for the end of their
 *   animation. Outside phase 1 a probe keeps him away from walls, and a wall
 *   hit from the front while he falls turns him to the wall and asks for phase
 *   5. At the end his frame is copied to the drawn model. Returns nothing.
 * Evidence: The accepted LEVEL_01:0x064FF8 calls this body and then
 *   LEVEL_01:0x065028, which starts the animation of the next phase and sets
 *   the launch speed from the forward axis. func_03F6D0 probes the ground and
 *   func_01B8E0 clips a probe step. The field at 0x36C receives the state 0x31
 *   in the accepted LEVEL_01:0x064F90. The names holder and launch are
 *   inferred.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x05AEC8
 */

/* LEVEL_22.REL:0x05AEC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct SurfaceType {
    char pad00[0x24];
    unsigned int key;
};

struct Surface {
    char pad00[0x40];
    SurfaceType *type;
};

struct Player {
    Matrix frame;
    char pad040[0xC2];
    unsigned short animation;
    char pad104[4];
    unsigned short phase;
    char pad10A[0x1D2];
    float groundHeight;
    float floorHeight;
    char pad2E4[0x50];
    Surface *surface;
    char pad338[0x34];
    int state;
    char pad370[0x22C];
    Matrix *model;
};

struct Launch {
    Vec4 from;
    Vec4 to;
    char pad20[0xC];
    Vec3 step;
    float bounce;
    char pad3C[8];
    int nextPhase;
    unsigned int frames;
    Matrix *target;
    unsigned char skipGround;
};

struct Spring {
    float stiffness;
    float damping;
    float limit;
};

struct Hit {
    Vec3 normal;
    unsigned short flags;
    unsigned short material;
    void *object;
    int kind;
    int pad18[2];
};

extern "C" {
extern float D_0014E61C;
extern const float D_0016B2C4;
extern const float D_0016B2C8;
extern const float D_0016B2CC;
extern const Vec3 D_0016C1D0;
extern const Spring D_0016C1E0;
extern Launch D_0018ADB0;

extern float sqrtf(float x);
extern int func_01B8E0(Vec4 *out, Vec4 *point, Vec4 *push, Vec4 *delta, float *distance, Hit *hit, Vec4 *from, int mask, float radius, int value, int excluded);
extern int func_03F6D0(Player *player, float *height, float *water, int *status, Vec3 *normal, float reach, float scale);
extern int func_06F5B8(Matrix *model, int layer);
extern void func_06F718(Matrix *model, unsigned int animation, float blend, int offset, int active, float time);
extern void *func_0FC248(Vec4 *out, const Vec4 *a, const Vec4 *b, float t);
extern Matrix *func_0FC3B0(Matrix *out, Vec4 *rotation);
extern void func_0FC3D8(Vec4 *out, Matrix *matrix);
extern void func_0FE030(Vec3 *out, const Matrix *matrix, const Vec3 *local);
void func_05ADA8(Player *player);
}

template <class T> inline const T &Min(const T &a, const T &b)
{
    return a < b ? a : b;
}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

template <class A, class B> inline void Add(A *out, const B *step)
{
    out->x += step->x;
    out->y += step->y;
    out->z += step->z;
}

template <class A, class B, class C> inline void Subtract(A *out, const B *a, const C *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Scale(Vec3 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

template <class A, class B> inline void Move(A *out, const B *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

template <class A, class B> inline float Dot(const A *a, const B *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

template <class A, class B> inline void Negate(A *out, const B *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

inline void Copy(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

inline void Normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float scale = 1.0f / Sqrt(squared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

inline void SetHeight(Player *player, float height)
{
    player->frame.position.y = height;
    player->groundHeight = height;
    player->floorHeight = height;
}

inline void UpdateSpring(float *value, float *velocity, float target, const Spring *spring, int steps)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int i;

    for (i = 0; i < steps; i++) {
        *velocity = (target - *value) * stiffness - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

void func_05ADA8(Player *player)
{
    switch (player->phase) {
    case 1:
        D_0018ADB0.frames++;
        if (D_0018ADB0.frames >= 33) {
            if (D_0018ADB0.frames == 33) {
                Vec3 target;

                func_0FE030(&target, D_0018ADB0.target, &D_0016C1D0);
                Subtract(&D_0018ADB0.step, &target, &player->frame.position);
                Scale(&D_0018ADB0.step, 0.125f);
                func_0FC3D8(&D_0018ADB0.from, &player->frame);
                func_0FC3D8(&D_0018ADB0.to, D_0018ADB0.target);
            }
            if (D_0018ADB0.frames < 41)
                Add(&player->frame.position, &D_0018ADB0.step);
            if (D_0018ADB0.frames < 41) {
                Vec4 rotation;
                float blend = (D_0018ADB0.frames + 1.0f - 33.0f) / 8.0f;

                func_0FC248(&rotation, &D_0018ADB0.from, &D_0018ADB0.to, blend);
                func_0FC3B0(&player->frame, &rotation);
            }
        }
        break;
    case 2:
        Add(&player->frame.position, &D_0018ADB0.step);
        break;
    case 3: {
        float height;

        D_0018ADB0.step.y -= 0.01f;
        Add(&player->frame.position, &D_0018ADB0.step);
        height = 0.0f;
        if (!D_0018ADB0.skipGround) {
            int result = func_03F6D0(player, &height, 0, 0, 0, 0.0f, D_0016B2C4);

            if (player->surface && player->surface->type->key == 0xB90E7A60) {
                player->animation = 0x46;
                SetHeight(player, height);
            } else if (result == 0) {
                SetHeight(player, height);
                D_0018ADB0.nextPhase = 4;
            }
        }
        break;
    }
    case 4:
    case 7:
        if (func_06F5B8(player->model, 0)) {
            player->animation = 0;
            player->state = 0;
            func_06F718(player->model, 0, 0.1f, 0, 1, 0.0f);
        }
        break;
    case 5:
        if (func_06F5B8(player->model, 0))
            D_0018ADB0.nextPhase = 6;
        break;
    case 6: {
        float height;

        UpdateSpring(&D_0018ADB0.step.y, &D_0018ADB0.bounce, (0.041666668f * STEP), &D_0016C1E0, Min((int)(D_0014E61C * 59.998802f), 2));
        player->frame.position.y -= D_0018ADB0.step.y;
        height = 0.0f;
        if (func_03F6D0(player, &height, 0, 0, 0, 0.0f, D_0016B2C4) == 0) {
            SetHeight(player, height);
            D_0018ADB0.nextPhase = 7;
        }
        break;
    }
    }
    if (player->phase != 1) {
        Vec4 position;
        Hit hit;
        Vec4 point;
        Vec4 push;
        Vec4 delta;
        float distance;
        float height;

        Move(&position, &player->frame.position);
        position.y += D_0016B2CC;
        position.w = D_0016B2C8;
        if (func_01B8E0(&position, &point, &push, &delta, &distance, &hit, &position, 0x68, position.w, 0, 0)) {
            if (player->phase == 3 && Dot(&hit.normal, &player->frame.forward) <= -0.866f) {
                D_0018ADB0.nextPhase = 5;
                Negate(&player->frame.forward, &hit.normal);
                Cross(&player->frame.right, &player->frame.up, &player->frame.forward);
                player->frame.right.w = 0.0f;
                Normalize(&player->frame.right);
                Cross(&player->frame.up, &player->frame.forward, &player->frame.right);
                player->frame.up.w = 0.0f;
            }
        }
        height = position.y - D_0016B2CC;
        player->frame.position.x = position.x;
        if (player->frame.position.y < height)
            player->frame.position.y = height;
        player->frame.position.z = position.z;
    }
    Copy(player->model, &player->frame);
}
