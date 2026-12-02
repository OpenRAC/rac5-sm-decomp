/* Handles the actor state-16 effect and the two private callback events.
 *
 * Isolated SN link: 520 bytes exact with gnu-ee-trial-divpad.
 * Review the joint lookup failure path and integrate the measured division-padding route.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char reserved_00[0x5c];
    float anchor[3];
    float other_anchor[3];
    char reserved_74[0x40];
    Vec3 direction;
    char reserved_c0[0x1a];
    unsigned char event;
} State;

typedef struct {
    char reserved_00[0x45];
    unsigned char state_id;
    char reserved_46[0x12];
    State *state;
} Actor;

typedef struct Mat {
    float m[16];
} Mat;

struct Obj;
struct Voice;
struct O07C670;

typedef struct {
    char reserved_00[0x14];
    float args[4];
} Sound;

extern Sound *D_001F7774;
extern char D_00212318[], D_00212330[], D_00212348[], D_00212360[],
            D_00212378[], D_003839C8[];
extern int func_0766B0(char *actor, int flag);
extern void func_195868(Actor *actor, int count, char *params0, char *params1,
                       char *params2, char *params3, char *params4,
                       char *params5, char *params6);
extern void func_07A5B0(struct Obj *actor, int sound, struct Voice **handle,
                       int loop, int c4, int b1, unsigned char priority, int b0,
                       float f0, float f1, float f2, float f3);
extern void func_076268(struct O07C670 *actor, int notify);
extern void func_076C78(void *actor, float *result, int id);
extern float func_076A90(struct Obj *actor, Mat *result, int id);
extern void func_11B638(void *out, void *matrix, void *actor);

void func_186740(Actor *actor)
{
    State *state = actor->state;
    Mat matrix;
    float length_squared;
    float scale;

    if (actor->state_id == 16) {
        Sound *sound;

        if (!func_0766B0((char *)actor, 0))
            return;
        func_195868(actor, 5, D_00212318, D_00212360, 0, D_00212348,
                    D_00212378, D_003839C8, D_00212330);
        sound = D_001F7774;
        if (sound != 0)
            func_07A5B0((struct Obj *)actor, (int)sound, 0, 0, 0, 0, 0, 1,
                        sound->args[0], sound->args[1],
                        sound->args[2], sound->args[3]);
        func_076268((struct O07C670 *)actor, 1);
    } else if (state->event == 1) {
        Vec3 *direction = &state->direction;

        func_076C78(actor, state->anchor, 20);
        func_076A90((struct Obj *)actor, &matrix, 20);
        func_11B638(&matrix, &matrix, actor);
        direction->x = -matrix.m[4];
        direction->y = -matrix.m[5];
        direction->z = -matrix.m[6];
        length_squared = direction->x * direction->x
                       + direction->y * direction->y
                       + direction->z * direction->z;
        if (!(length_squared < 0.0000002384185791015625f)) {
            scale = 1.0f / __builtin_sqrtf(length_squared);
            direction->x *= scale;
            direction->y *= scale;
            direction->z *= scale;
        }
        func_076C78(actor, state->other_anchor, 17);
    } else if (state->event == 2) {
        func_076C78(actor, state->anchor, 14);
    }
}
