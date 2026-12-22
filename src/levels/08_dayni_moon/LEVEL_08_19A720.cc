/* RAC5 role
 * Symbol: func_19A720
 * Name: HappyRamVehicle_update
 * Kind: descriptive
 * Subsystem: Moby classes / HappyRamVehicle
 * Confidence: high
 * Behavior: Runs one frame of the ram vehicle. It ages the queue of recent
 *   hits and looks for a target when idle. States 0 and 1 drive toward the
 *   target, and state 1 returns to 0 when the timer ends or the target is
 *   gone; state 2 stands still; state 3 slides with the stored velocity until
 *   the animation has ended; state 4 plays a two-step effect and then goes to
 *   state 5, which fades the object. In states 0 to 2 the sign of the speed
 *   selects the forward or the backward animation. Vehicles within 20 units
 *   call the contact check.
 * Evidence: The function is the update slot of the class HappyRamVehicle.
 *   func_1FA760 gives a goal position, func_187920 turns it into steering,
 *   func_034FD0 applies the steering, func_084C98 starts an animation,
 *   func_084A40 reports its end and func_1FAB38 tests the object against the
 *   records of the driver. The meaning of the states is inferred from these
 *   calls.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19A720; one complete USA placement
 */

/* LEVEL_08.REL:0x19A720 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    unsigned char bytes[4];
} Steps;

typedef struct Object Object;

typedef struct {
    char *driver;
} Config;

typedef struct {
    float speed;
    char pad_04[0x14];
    char queue[0x2C];
    char effect[0x1C];
    Object *target;
    float distance;
    char pad_68[4];
    float velocity[2];
    char work[0xB];
    unsigned char animation;
} State;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    char pad_40[5];
    unsigned char state;
    unsigned char step;
    char pad_47[0xD];
    Config *config;
    State *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

extern char D_0026D9A0[];
extern char D_0026D990[];
extern Steps D_0026D988;
extern int D_00259018;

extern void func_2200D8(char *queue);
extern void func_19AF80(Object *object);
extern int func_1FA760(char *driver, Object *object, Vec4 *out, Vec4 *position);
extern void func_187920(State *data, Object *object, float *out, Vec4 *goal, char *tuning, int mode);
extern void func_034FD0(State *data, Object *object, char *tuning, float x, float y);
extern void func_084C98(Object *object, unsigned int index, float blend, int a, int b, float start);
extern int func_084A40(Object *object, int index);
extern void func_014240(Object *object, char *work, float *velocity, char *tuning);
extern int func_20A480(char *effect, Object *object, unsigned char *step, Steps steps, float time);
extern void func_07B030(Object *object);
extern void func_07B090(Object *object, int amount);
extern int func_1FAB38(char *driver, Object *object);

static __inline__ void PlayAnimation(Object *object, unsigned int index)
{
    State *data = object->data;

    if (data->animation != index) {
        data->animation = index;
        func_084C98(object, index, 0.15f, 0, 1, 0.0f);
    }
}

static __inline__ void PlayDriveAnimation(Object *object)
{
    State *data = object->data;

    if (data->speed > 0.0033333336f)
        PlayAnimation(object, 3);
    else if (data->speed <= -0.0033333336f)
        PlayAnimation(object, 2);
}

void func_19A720(Object *object)
{
    State *data = object->data;
    Config *config = object->config;

    func_2200D8(data->queue);
    if (object->state == 0)
        func_19AF80(object);
    switch (object->state) {
    case 0: {
        Vec4 goal;
        Vec2 steer;

        func_1FA760(config->driver, object, &goal, &data->target->position);
        func_187920(data, object, &steer.x, &goal, D_0026D9A0, 0);
        func_034FD0(data, object, D_0026D9A0, steer.x, steer.y);
        PlayDriveAnimation(object);
        break;
    }
    case 1: {
        Vec4 goal;
        Vec2 steer;

        func_1FA760(config->driver, object, &goal, &data->target->position);
        func_187920(data, object, &steer.x, &goal, D_0026D9A0, 1);
        func_034FD0(data, object, D_0026D9A0, steer.x, steer.y);
        object->timer -= 1.0f;
        if ((data->target->flags & 6) || object->timer <= 0.0f)
            object->state = 0;
        PlayDriveAnimation(object);
        break;
    }
    case 2:
        func_034FD0(data, object, D_0026D9A0, 0.0f, 0.0f);
        PlayDriveAnimation(object);
        break;
    case 3:
        func_014240(object, data->work, data->velocity, D_0026D990);
        func_034FD0(data, object, D_0026D9A0, 0.0f, 0.0f);
        if (func_084A40(object, 0))
            object->state = 0;
        break;
    case 4:
        if (func_20A480(data->effect, object, &object->step, D_0026D988, 0.4f)) {
            func_07B030(object);
            object->state = 5;
        }
        break;
    case 5:
        func_07B090(object, D_00259018);
        break;
    }
    if (data->distance < 20.0f)
        func_1FAB38(config->driver, object);
}

}
