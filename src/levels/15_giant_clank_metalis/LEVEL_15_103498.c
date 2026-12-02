/* Advances the actor's position and composes and scales its transform. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct { float e[9]; } Basis;

typedef struct {
    Basis basis;
    Vec3 translation;
} Transform;

typedef struct {
    char pad00[0x50];
    Vec3 velocity;
    float step;
    Transform local;
    Transform parent;
    Transform world;
    char padF0[0x210 - 0xF0];
    Vec3 position;
    char pad21C[0x228 - 0x21C];
    float scale;
} Actor;

extern void func_0EC3A0(float *out, float *parent, float *local);
extern void func_0ECE10(int mode, Basis *out, float x, float y, float z);

static __inline__ void AddScaled(Vec3 *out, const Vec3 *velocity, float scale)
{
    out->x += velocity->x * scale;
    out->y += velocity->y * scale;
    out->z += velocity->z * scale;
}

static __inline__ void CopyVec3(Vec3 *out, const Vec3 *source)
{
    out->x = source->x;
    out->y = source->y;
    out->z = source->z;
}

void func_103498(Actor *actor)
{
    Vec3 *position = &actor->position;
    Vec3 *translation = &actor->local.translation;

    AddScaled(position, &actor->velocity, actor->step);
    CopyVec3(translation, position);
    func_0EC3A0((float *)&actor->world, (float *)&actor->parent, (float *)&actor->local);
    func_0ECE10(0, &actor->world.basis, actor->scale, actor->scale, actor->scale);
    actor->step = -actor->step;
}
