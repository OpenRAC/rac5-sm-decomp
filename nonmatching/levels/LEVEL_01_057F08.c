/* Apply the requested chase state and record it in the two state fields. */
/* USA REL, representative placement. 128 code words differ, first at +0x1C. Seven table entries differ.
   Revisit after the following evidence is available. Recover case 5 floating-point lifetimes and land sqrtf at its retail relocation. */
typedef struct Obj Obj;

typedef struct {
    unsigned char pad00[8];
    float playback_rate;
} Animation;

typedef struct {
    unsigned char pad00[0x48];
    Animation *animation;
} Pose;

struct Obj {
    unsigned char pad00[0x102];
    unsigned short pad102;
    unsigned char pad104[4];
    unsigned short state, displayed_state;
    unsigned char pad10C[0x168 - 0x10C];
    int turn_direction;
    unsigned char pad16C[0x1B8 - 0x16C];
    float turn_speed;
    unsigned char pad1BC[0x240 - 0x1BC];
    float horizontal_speed;
    unsigned char pad244[0x36C - 0x244];
    int pose_id;
    unsigned char pad370[0x578 - 0x370];
    float pad578;
    unsigned char pad57C[0x59C - 0x57C];
    Pose *main_pose;
    unsigned char pad5A0[4];
    void *secondary_pose;
    unsigned char pad5A8[0xC98 - 0x5A8];
    float velocity_x;
    unsigned char padC9C[4];
    float velocity_z;
    unsigned char padCA4[0xCB4 - 0xCA4];
    float turn_phase, turn_target, turn_step;
    unsigned char padCC0[4];
    unsigned int requested_state;
    unsigned char padCC8[4];
    float timer;
    unsigned char padCD0[0xCE0 - 0xCD0];
    int transition_flag;
    unsigned char padCE4[0xCF0 - 0xCE4];
    int handle, effect;
};

extern unsigned char D_00238F30;
extern void func_135EB8(int *, Pose *, int);
extern void func_135EA0(int *);
extern void func_135EB0(Pose *, int);
extern void func_135EC0(int);
extern void func_131468(void *);
extern int func_04DA70(Obj *, int, int, int, float, float);
extern void func_07CD28(Pose *, unsigned int, float, int, int, float);
extern int func_058218(Obj *);
extern float sqrtf(float);

void func_057F08(Obj *obj)
{
    unsigned short state;

    if (obj->state == obj->requested_state) {
        return;
    }

    switch (obj->requested_state) {
    case 1:
        if (obj->handle == 0 && D_00238F30 == 0) {
            func_135EB8(&obj->handle, obj->main_pose, 0);
        }
        func_135EA0(&obj->effect);
        break;
    case 10:
        if (func_058218(obj)) {
            obj->requested_state = 2;
            obj->timer = 60.001194f;
        } else {
            obj->requested_state = 3;
        }
        /* fall through */
    case 3:
        func_135EB0(obj->main_pose, 1);
        if (func_04DA70(obj, 0x45, 0, 1, 0.25f, 0.0f)) {
            obj->main_pose->animation->playback_rate = 0.8f;
        }
        obj->turn_target = 0.15999681f;
        obj->turn_step = 0.0063997447f;
        obj->turn_phase = 0.0f;
        goto release;
    case 2:
    case 4:
        obj->turn_step = 0.0063997447f;
        break;
    case 5:
        obj->turn_direction = obj->turn_target > 0.0f ? 1 : 2;
        obj->turn_step = 0.0063997447f;
        obj->turn_speed = obj->turn_target;
        obj->horizontal_speed = sqrtf(obj->velocity_x * obj->velocity_x +
                                      obj->velocity_z * obj->velocity_z);
        func_04DA70(obj, 5, 0, 1, 0.2f, 0.0f);
        break;
    case 6:
        func_131468(obj->secondary_pose);
        if (func_04DA70(obj, 0x46, 0, 1, 0.25f, 0.4f)) {
            obj->main_pose->animation->playback_rate = 1.5f;
        }
        obj->transition_flag = 0;
        break;
    case 7:
        func_135EB0(obj->main_pose, 4);
        if (func_04DA70(obj, 0x13, 0, 1, 0.25f, 0.0f)) {
            obj->main_pose->animation->playback_rate = 1.0f;
        }
        obj->turn_step = 0.0063997447f;
        goto release;
    case 8:
        obj->pose_id = 0x3D;
        func_07CD28(obj->main_pose, 0x3D, 0.25f, 0, 1, 0.0f);
        obj->main_pose->animation->playback_rate = 1.0f;
        obj->turn_step = 0.0063997447f;
release:
        if (obj->handle) {
            func_135EC0(obj->handle);
            obj->handle = 0;
        }
        break;
    }

    state = obj->requested_state;
    obj->displayed_state = state;
    obj->state = state;
}
