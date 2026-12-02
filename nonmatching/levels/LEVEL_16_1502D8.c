/*
 * USA LEVEL_16:0x1502D8. Reconstructed from the retail flag return routine.
 * Records a non-null actor, optionally announces the return to both players,
 * and moves the flag back to its home transform with a vertical offset.
 *
 * Pinned GNU EE at -O2 -G0 links 428 bytes for the 432-byte body.
 * The first differing word is at offset 0x4c. Revisit the position base
 * lifetime across the two-player loop and the layout of the loop's arms.
 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Transform {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Transform;

struct Actor;

typedef struct FlagState {
    struct Actor *actor;
    int team;
} FlagState;

typedef struct FlagHome {
    const Transform *transform;
} FlagHome;

typedef struct Flag {
    Transform transform;
    char pad_40[5];
    unsigned char state;
    char pad_46[0xe];
    FlagHome *home;
    FlagState *data;
    char pad_5c[8];
    int flags;
} Flag;

extern void func_1173B0(char *actor);
extern void func_0A7F48(int index, int previous, int id);
extern char D_001D3F68[];
extern char D_001D3F80[];

void func_1502D8(Flag *flag, struct Actor *actor, int announce)
{
    FlagState *state = flag->data;
    FlagHome *home = flag->home;
    Vec4 *position;
    Vec4 *up;
    const Transform *transform;
    float up_x;
    float position_x;
    int index;

    if (actor != 0) {
        func_1173B0((char *)actor);
    }
    position = &flag->transform.position;
    up = &flag->transform.up;
    if (announce) {
        for (index = 0; index < 2; ++index) {
            if (state->team) {
                func_0A7F48(index, (int)D_001D3F68, 0x69c);
            } else {
                func_0A7F48(index, (int)D_001D3F80, 0x69b);
            }
        }
    }

    state->actor = actor;
    transform = home->transform;
    flag->transform.forward.x = transform->forward.x;
    flag->transform.forward.y = transform->forward.y;
    flag->transform.forward.z = transform->forward.z;
    flag->transform.forward.w = transform->forward.w;
    flag->transform.right.x = transform->right.x;
    flag->transform.right.y = transform->right.y;
    flag->transform.right.z = transform->right.z;
    flag->transform.right.w = transform->right.w;
    up_x = transform->up.x;
    flag->transform.up.x = up_x;
    flag->transform.up.y = transform->up.y;
    flag->transform.up.z = transform->up.z;
    flag->transform.up.w = transform->up.w;
    position_x = transform->position.x;
    flag->transform.position.x = position_x;
    flag->transform.position.y = transform->position.y;
    flag->transform.position.z = transform->position.z;
    flag->transform.position.w = transform->position.w;
    flag->transform.position.x = position_x + up_x * 1.1f;
    position->y += up->y * 1.1f;
    position->z += up->z * 1.1f;
    flag->state = 0;
    flag->flags &= ~0x20;
}
