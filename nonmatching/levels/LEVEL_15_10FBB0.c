/* LEVEL_15:0x10FBB0. Turns the actor toward its target and advances its pose. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float e[9]; } Rotation;

typedef struct {
    char pad_00[0x34];
    float max_speed;
    float acceleration;
    char pad_3C[0x10];
    float pose_rate;
} MoveConfig;

typedef struct {
    char pad_00[8];
    unsigned char pending;
    unsigned char pad_09;
    unsigned char flags;
    unsigned char pad_0B;
    char pad_0C[0xC];
    float speed;
    float time_left;
    Vec3 target;
    char pad_2C[0x10];
    float local[9];
    Vec3 position;
    float parent[12];
    float world[12];
    float attachment[12];
    char pad_FC[0x128];
    Vec3 direction;
    float scale;
    char pad_234[4];
    int active;
    float turn_rate;
    char pad_240[0x94];
    MoveConfig *config;
    char pad_2D8[0xE0];
    float pose_time;
} Actor;

extern float D_002F3D98[];
extern float D_001700A8[3];
extern float D_002EFE1C[];
extern float sqrtf(float);
extern float fabsf(float);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float response, float damping);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference_up, Vec3 *alternate);
extern void func_0EC3A0(float *out, float *parent, float *local);
extern void func_0ECE10(int flag, Rotation *basis, float x, float y, float z);
extern void func_0EC9F8(float *out, void *unused, const float *source, float x, float y, float z);

void func_10FBB0(Actor *actor)
{
    MoveConfig *config = actor->config;
    Vec3 delta;
    Vec3 *heading = (Vec3 *)(actor->local + 6);
    float length2;
    float speed;
    float scale;

    delta.x = actor->target.x - actor->position.x;
    delta.y = actor->target.y - actor->position.y;
    delta.z = actor->target.z - actor->position.z;
    length2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(length2 < 2.3841858e-7f)) {
        float inv = 1.0f / sqrtf(length2);
        actor->direction.x = inv * delta.x;
        actor->direction.y = inv * delta.y;
        actor->direction.z = inv * delta.z;
    }
    func_0E5BB8(heading, &actor->turn_rate, &actor->direction, 0.16666667f, 0.84648168f);
    func_0EB9C8((Vec3 *)actor->local, (Vec3 *)(actor->local + 3), heading,
                (Vec3 *)(D_002F3D98 + 3), (Vec3 *)actor->local);

    speed = actor->speed + config->acceleration;
    speed = (speed + config->max_speed - fabsf(config->max_speed - speed)) * 0.5f;
    actor->speed = speed;
    actor->position.x = actor->position.x + heading->x * speed;
    actor->position.y = actor->position.y + heading->y * speed;
    actor->position.z = actor->position.z + heading->z * speed;
    actor->pose_time = actor->speed * config->pose_rate * 0.5f;

    func_0EC3A0(actor->world, actor->parent, actor->local);
    func_0ECE10(0, (Rotation *)actor->world, actor->scale, actor->scale, actor->scale);
    scale = D_002EFE1C[11];
    func_0EC9F8(actor->attachment, 0, actor->world, D_001700A8[0], D_001700A8[1], D_001700A8[2]);
    func_0ECE10(0, (Rotation *)actor->attachment, scale, scale, scale);

    actor->time_left -= 1.0f;
    if ((actor->flags & 2) == 0 || actor->time_left < 0.0f) {
        actor->active = 0;
        actor->pending = 1;
    }
}

/* gnu-ee-trial-divpad, 2 linked USA placements. 652/676 bytes, 163 differing words, first difference +0x8.
 * Reopen when the following evidence is available.
 * Recover why the retail code keeps the base of D_002F3D98 across sqrtf and how the caller owns the temporary vector lifetime.
 */
