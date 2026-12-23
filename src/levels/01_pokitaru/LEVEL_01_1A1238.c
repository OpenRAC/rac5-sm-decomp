/* RAC5 role
 * Symbol: func_1A1238
 * Name: FlyShipAnimation
 * Kind: descriptive
 * Subsystem: Vehicles / Ratchet ship animation
 * Confidence: high
 * Behavior: Runs one flight step of the ship animation. On arrival or
 *   departure it blends between the start place and the first path point, then
 *   follows the path with a speed read from the path points, moves the ship
 *   and turns it with springs that run at most two steps per frame, and turns
 *   a camera matrix that follows its own path toward the ship. It emits the
 *   engine exhaust, places the player and the second model at the ship, and
 *   picks the next phase when both paths are finished or the player skips.
 * Evidence: The caller at LEVEL_01:0x1A0298 is the ship animation step and
 *   calls this function in phase 1. func_1A0F48 returns the two paths for the
 *   animation kind, func_014E58 is the accepted path step, func_015F38 the
 *   accepted sprung turn with bank, and func_10C5C0 and func_10C2F0 are the
 *   accepted RatchetShipExhaust particle functions. The accepted reset
 *   function LEVEL_01:0x1A0FB8 fills the same record.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1A1238; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1A1238 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
} Matrix;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    Vec3 position;
    float *speed;
} PathPoint;

typedef struct {
    int count;
    PathPoint *points;
} Path;

typedef struct {
    char pad_00[0x10];
    Matrix *node;
    float speed;
    float camera_speed;
    float turn_scale;
    SpringSettings turn;
    float start_turn_scale;
    SpringSettings start_turn;
    float camera_turn_scale;
    SpringSettings camera_turn;
    float start_time;
    float start_delay;
    float acceleration;
    float camera_acceleration;
    SpringSettings move;
} Ship;

typedef struct {
    Vec3 turn_speed;
    Vec3 camera_turn_speed;
    float bank;
    float bank_speed;
    float camera_bank;
    float camera_bank_speed;
    unsigned char point;
    unsigned char camera_point;
    unsigned char finished;
    unsigned char visible;
    Vec3 path_position;
    Vec3 camera_path_position;
    float speed;
    float camera_speed;
    unsigned char group;
    unsigned char starting;
    float target_speed;
    float camera_target_speed;
    float speed_step;
    float camera_speed_step;
    Vec3 target;
    Vec3 velocity;
    Matrix camera;
    Matrix start;
    char pad_F8[0xC];
    Matrix *copy;
    unsigned char countdown;
    unsigned char skip;
} Data;

typedef struct {
    char pad_00[0x45];
    unsigned char kind;
    unsigned char phase;
    char pad_47[0xD];
    Ship *ship;
    Data *data;
    char pad_5C[0x14];
    float time;
} Animation;

typedef struct {
    char bytes[0x40];
} Joints;

extern float D_001EF29C;
extern char *D_00208AB0;
extern float D_00208AB4;
extern unsigned int D_00208AB8;
extern Joints D_00208AC0;
extern unsigned int D_00208B50;
extern Joints D_00208B58;
extern char D_00235140[];
extern Joints D_00396F50;

extern float sinf(float x);
extern float sqrtf(float x);
extern void func_03C0E8(char *object, unsigned int enabled);
extern void func_04BF08(char *object, Matrix *matrix);
extern int func_014E58(Vec3 *position, Vec3 *goal, Path *path, unsigned char *point, int step, float *progress, float speed, float ahead);
extern void func_015F38(Matrix *matrix, Vec3 *direction, Vec3 *turn_speed, float *bank, float *bank_speed, SpringSettings *turn, float scale);
extern void func_10C2F0(char *effect, unsigned int count, Joints *target, Joints *current, float height);
extern void func_10C5C0(char *effect, int joint, unsigned int count, Joints *storage, float height);
extern void func_1A0E80(int on);
extern int func_1A0F48(Animation *animation, Path **path, Path **camera_path);
extern void func_1A2D90(Animation *animation);

static inline int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
{
    int frames = (int)(D_001EF29C * 59.998802185058594f);
    int maximum = 2;
    int count = *MinInt(&frames, &maximum);
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *velocity * damping;

        *velocity = next;
        if (next > limit)
            *velocity = limit;
        else if (next < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

static inline void SpringVector(Vec3 *value, Vec3 *velocity, const Vec3 *target, const SpringSettings *settings)
{
    Spring(&value->x, target->x, &velocity->x, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->y, target->y, &velocity->y, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->z, target->z, &velocity->z, settings->stiffness, settings->damping, settings->limit);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    float rest = 1.0f - t;

    out->x = a->x * rest + b->x * t;
    out->y = a->y * rest + b->y * t;
    out->z = a->z * rest + b->z * t;
}

static inline void ShowPart(int joint, unsigned int count, Joints *storage, float height)
{
    func_10C5C0(D_00208AB0, joint, count, storage, height);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Follow(Animation *animation, Matrix *matrix, Path *path, Vec3 *goal, unsigned char *point, float *speed,
                          float *target_speed, float *speed_step, float acceleration, int finished)
{
    Data *data = animation->data;

    if (!(data->finished & finished)
        && func_014E58(&matrix->position, goal, path, point, 1, 0, *speed * 0.033333335f * 0.9f, 1.1111112f))
        data->finished |= finished;
    if (path != 0 && path->points[*point].speed != 0) {
        *target_speed = *path->points[*point].speed;
        *speed_step = (*target_speed - *speed) * acceleration;
    }
    *speed += *speed_step;
    if ((*speed_step > 0.0f && *speed >= *target_speed - *speed_step)
        || (*speed_step < 0.0f && *speed <= *target_speed - *speed_step))
        *speed_step *= 0.5f;
    if ((*speed_step > 0.0f && *speed >= *target_speed) || (*speed_step < 0.0f && *speed <= *target_speed)) {
        *speed = *target_speed;
        *speed_step = 0.0f;
    }
}

static inline void Arrive(Animation *animation, const Vec3 *from, const Vec3 *to)
{
    Ship *ship = animation->ship;
    Data *data = animation->data;
    float t = animation->time / ship->start_time;

    if (t < 1.0f) {
        float angle = (t + 0.1f) * 1.02f;
        float blend;

        angle *= angle;
        blend = sinf((angle * 2.0f - 1.0f) * 1.5707964f) * 0.58f + 0.58f;
        Lerp(&data->target, from, to, blend);
    } else if (animation->time > ship->start_time + ship->start_delay) {
        Lerp(&data->target, &ship->node->position, to, 0.5f);
        data->starting = 0;
    }
    SpringVector(&ship->node->position, &data->velocity, &data->target, &ship->move);
}

static inline void Leave(Animation *animation, const Vec3 *from, const Vec3 *to)
{
    Ship *ship = animation->ship;
    Data *data = animation->data;
    float t = animation->time / ship->start_time;

    if (t < 1.0f) {
        float blend = sinf((t * 2.0f - 1.0f) * 1.5707964f) * 0.5f + 0.5f;

        Lerp(&ship->node->position, from, to, blend);
    } else if (animation->time > ship->start_time + ship->start_delay) {
        Lerp(&data->target, &ship->node->position, to, 0.5f);
        data->starting = 0;
    }
    SpringVector(&ship->node->position, &data->velocity, &data->target, &ship->move);
}

int func_1A1238(Animation *animation, float step)
{
    Vec3 direction;
    Matrix matrix;
    char *player = D_00235140;
    Path *path = 0;
    Path *camera_path = 0;
    Ship *ship = animation->ship;
    Data *data = animation->data;
    int i;

    func_03C0E8(player, 0);
    func_1A0E80(0);
    animation->time += step;
    if (data->skip) {
        animation->time += 1000.0f;
        data->finished = 5;
    }
    if (func_1A0F48(animation, &path, &camera_path)) {
        animation->phase = 0;
        return 1;
    }
    if (animation->kind == 1) {
        if (data->starting) {
            Copy(&direction, &data->start.forward);
            Arrive(animation, &path->points[0].position, &data->start.position);
            for (i = 0; i < 2; i++)
                ShowPart(i, D_00208AB8, &D_00208AC0, data->start.position.y);
        } else {
            SpringVector(&ship->node->position, &data->velocity, &data->target, &ship->move);
            Copy(&direction, &ship->node->forward);
            data->finished |= 1;
            for (i = 0; i < 2; i++)
                ShowPart(i + 2, D_00208AB8, &D_00208AC0, data->start.position.y);
        }
        for (i = 0; i < 2; i++)
            ShowPart(i + 4, D_00208B50, &D_00208B58, data->start.position.y);
    } else {
        if (data->starting) {
            Subtract(&direction, &path->points[1].position, &path->points[0].position);
            Leave(animation, &data->start.position, &path->points[0].position);
            for (i = 0; i < 2; i++) {
                ShowPart(i, D_00208AB8, &D_00208AC0, data->start.position.y);
                ShowPart(i + 4, D_00208B50, &D_00208B58, data->start.position.y);
            }
        }
        if (!data->starting) {
            Follow(animation, ship->node, path, &data->path_position, &data->point, &data->speed, &data->target_speed,
                   &data->speed_step, ship->acceleration, 1);
            Subtract(&direction, &data->path_position, &ship->node->position);
            func_10C2F0(D_00208AB0, D_00208B50, &D_00208B58, &D_00396F50, data->start.position.y);
        }
    }
    Normalize(&direction);
    if (data->starting)
        func_015F38(ship->node, &direction, &data->turn_speed, &data->bank, &data->bank_speed, &ship->start_turn, ship->start_turn_scale);
    else
        func_015F38(ship->node, &direction, &data->turn_speed, &data->bank, &data->bank_speed, &ship->turn, ship->turn_scale);
    Follow(animation, &data->camera, camera_path, &data->camera_path_position, &data->camera_point, &data->camera_speed,
           &data->camera_target_speed, &data->camera_speed_step, ship->camera_acceleration, 4);
    Subtract(&direction, &ship->node->position, &data->camera.position);
    direction.y = 0.0f;
    Normalize(&direction);
    func_015F38(&data->camera, &direction, &data->camera_turn_speed, &data->camera_bank, &data->camera_bank_speed, &ship->camera_turn,
                ship->camera_turn_scale);
    matrix = *ship->node;
    AddScaled(&matrix.position, &matrix.position, &matrix.up, D_00208AB4);
    func_04BF08(player, &matrix);
    *data->copy = matrix;
    if (data->finished == 5) {
        if (animation->kind == 1) {
            animation->time = 0.0f;
            func_1A2D90(animation);
            if (data->skip)
                animation->phase = 6;
            else
                animation->phase = 3;
        } else {
            animation->phase = 6;
        }
    }
    return animation->phase != 2;
}
