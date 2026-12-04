/*
 * USA LEVEL_16:161A90, 772 bytes. Pinned profile, GNU EE assembler.
 * The strict link emits 796 bytes and differs by 164 words starting at +0x00.
 * Reopen after identifying the near target callback and reviewing the
 * lifetimes of the saved transform rows around that call.
 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;
typedef struct Receiver Receiver;
typedef struct ReceiverOps ReceiverOps;
typedef struct Target Target;

struct ReceiverOps {
    char pad00[0x20];
    void (*notify)(Receiver *, int, float, int, Vec4 *, Vec4 *, Object *);
};

struct Receiver {
    char pad00[0x40];
    ReceiverOps *ops;
};

struct Target {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x55C];
    Receiver *receiver;
};

typedef struct Motion {
    char pad00[0x34];
    float speed, offset, rate;
    int mode;
    char pad44[0xC];
    unsigned short flags;
} Motion;

typedef struct ObjectState {
    Vec4 pose[4];
    Motion motion;
    char pad94[0x10];
    Target *target;
    char padA8[0x24];
    unsigned char notified, pending;
} ObjectState;

typedef struct PoseControl {
    char pad00[8];
    float rate;
} PoseControl;

struct Object {
    char pad00[0x30];
    Vec4 position;
    char pad40[5];
    unsigned char mode;
    char pad46[2];
    PoseControl *control;
    char pad4C[0xC];
    ObjectState *state;
    char pad5C[0x14];
    int timer;
};

extern unsigned char D_001D5A80[];
extern float D_002E5360;

extern int func_06FDC0(char *object);
extern int func_06FB50(Object *object, int flag);
extern int func_160C70(Object *object);
extern void func_160758(Object *object, unsigned char from, unsigned char to);
extern void func_06FCA8(Object *object, unsigned int index, float x, int a, int b, float y);
extern int func_186CE8(Motion *motion, void *pose, void *target,
                       const void *config, int flag);
extern int func_163950(void *position);

static __inline__ void copy_pose_row(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void func_161A90(Object *object)
{
    ObjectState *state = object->state;
    Target *target = state->target;
    Vec4 delta;
    Vec4 original[4];
    int motion;
    float distance_squared;

    delta.x = target->position.x - state->pose[3].x;
    delta.y = target->position.y - state->pose[3].y;
    delta.z = target->position.z - state->pose[3].z;
    delta.w = 0.0f;
    motion = func_06FDC0((char *)object);
    distance_squared = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;

    if (distance_squared <= 5.0625f) {
        if (!state->notified) {
            Receiver *receiver = target->receiver;

            receiver->ops->notify(receiver, 9, 0.0f, 1, &object->position, &delta, object);
            state->notified = 1;
        }
        if (func_06FB50(object, motion != 4)) {
            unsigned char next;
            state->pending = 0;
            next = (unsigned char)func_160C70(object);
            func_160758(object, object->mode, next);
        }
        return;
    }

    copy_pose_row(&original[2], &state->pose[2]);
    copy_pose_row(&original[0], &state->pose[0]);
    copy_pose_row(&original[1], &state->pose[1]);
    copy_pose_row(&original[3], &state->pose[3]);
    if (motion == 4 && func_06FB50(object, 0))
        func_06FCA8(object, 3, 0.15f, 0, 1, 0.0f);
    state->motion.flags |= 8;
    if (motion == 3 || (unsigned int)state->motion.mode - 3 < 2) {
        func_186CE8(&state->motion, state, &target->position, D_001D5A80, 0);
        object->control->rate = state->motion.speed * D_002E5360;
    }
    func_163950(&state->pose[3]);
    if (state->motion.mode == 1) {
        copy_pose_row(&state->pose[2], &original[2]);
        copy_pose_row(&state->pose[0], &original[0]);
        copy_pose_row(&state->pose[1], &original[1]);
        copy_pose_row(&state->pose[3], &original[3]);
        func_160758(object, object->mode, 0);
        object->timer = 0;
    }
}
