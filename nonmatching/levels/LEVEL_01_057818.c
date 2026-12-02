/* USA LEVEL_01:0x057818. Update and rotate the damped camera target. */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
} View;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0xC4C];
    int segment;
    float fraction;
    float prefix;
    float distance;
    char padC98[0xB4];
    float lead;
    char padD50[8];
    float angle;
    char padD5C[4];
    float target[3];
    float velocity[3];
    union {
        float initial[3];
        Vec3 candidate;
    } probe;
    unsigned char found;
} CameraActor;

extern void func_03BE20(void *actor);
extern int func_057100(Vec3 *candidate, int segment, int target,
                       float distance, float prefix, float fraction);
extern unsigned int func_003450(void);
extern void func_1240C0(float *matrix, float angle);
extern void func_125C08(Vec3 *out, const float *matrix, const Vec3 *point);

int func_057818(Vec3 *out, CameraActor *actor, int target, const Vec3 *offset)
{
    int previous;
    float rotation[9];
    Vec3 delta;

    func_03BE20(actor);
    previous = actor->found;
    actor->found = func_057100(&actor->probe.candidate, actor->segment, target,
                               actor->distance + actor->lead, actor->prefix, actor->fraction);
    if (!actor->found)
        return 0;

    if (previous) {
        int i;

        actor->target[0] += offset->x;
        actor->target[1] += offset->y;
        actor->target[2] += offset->z;
        for (i = 0; i < 3; i++) {
            float base = actor->probe.initial[i];
            float displacement = actor->target[i] - base;
            float velocity = (actor->velocity[i] + displacement * (1.0f / 12.0f)) *
                             0.9200444221496582f;
            displacement = velocity + displacement * 0.9200444221496582f;
            actor->target[i] = displacement + base;
            actor->velocity[i] = velocity - displacement * (1.0f / 12.0f);
        }
    } else {
        const View *view = (const View *)func_003450();
        Vec3 p;
        p.x = actor->position.x + view->forward.x * actor->lead;
        p.y = actor->position.y + view->forward.y * actor->lead;
        p.z = actor->position.z + view->forward.z * actor->lead;
        actor->probe.initial[0] = p.x;
        actor->probe.initial[1] = p.y;
        actor->probe.initial[2] = p.z;
        actor->target[0] = p.x;
        actor->target[1] = p.y;
        actor->target[2] = p.z;
        actor->velocity[2] = 0.0f;
        actor->velocity[1] = 0.0f;
        actor->velocity[0] = 0.0f;
    }

    delta.x = actor->target[0] - actor->position.x;
    delta.y = actor->target[1] - actor->position.y;
    delta.z = actor->target[2] - actor->position.z;
    func_1240C0(rotation, actor->angle);
    func_125C08(&delta, rotation, &delta);
    out->x = actor->position.x + delta.x;
    out->y = actor->position.y + delta.y;
    out->z = actor->position.z + delta.z;
    return 1;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 576 of 604 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Trace the three-candidate array and lead state through func_057A78 and recover the camera structure extent.
 */
