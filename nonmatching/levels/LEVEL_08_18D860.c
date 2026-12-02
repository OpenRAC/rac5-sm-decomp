/* USA REL, pinned compiler and linker.
 * 1108/1104 text bytes, first difference 0x8.
 * Packed table first difference 0x0.
 * Revisit model-index lifetime across the extracted state cases.
 */
/* Dayni Moon actor state transition. The previous state is supplied by
 * the caller, and requests 0 and 1 are stored as states 6 and 8.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct {
    unsigned char pad00[4];
    const Vec4 *positions;
} PositionSource;
typedef struct {
    float x, z, f08, f0c;
    struct PositionControl *position_control;
    unsigned char pad14[8];
    float f1c, f20, f24;
    unsigned char pad28[8];
    PositionSource *source;
} ActorData;
typedef struct {
    unsigned short index;
    unsigned char pad02, table_index;
    unsigned char pad04[0x3c];
    Vec3 direction;
    float x, z;
    unsigned char counter, pad55, counter2, counter3;
} ActorState;
typedef struct {
    unsigned char pad00[8];
    float speed;
} Anim;
typedef struct {
    unsigned char pad00[0x20];
    Vec4 direction, position;
    unsigned char pad40[5], state, pad46[2];
    Anim *anim;
    unsigned char pad4c[8];
    ActorData *data;
    ActorState *transition;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
} Actor;
typedef struct {
    unsigned char pad00[0x60];
    void *entries, *nodes;
} Chain;

extern Chain D_0027E978[];
extern int rand(void);
extern float func_084B98(Actor *, unsigned int);
extern void func_084AC8(Actor *, float, unsigned int);
extern void func_084C98(Actor *, unsigned int, float, int, int, float);
extern void func_18D600(Actor *, float, float, float);
extern void func_08CF40(struct PositionControl *, Vec3 *);
extern void func_09D778(Chain *, unsigned int);

void func_18D860(Actor *actor, int previous_state, int requested_state)
{
    ActorData *data = actor->data;
    ActorState *transition = actor->transition;
    unsigned char state = requested_state;
    Vec3 position;

    if (state == (unsigned char)previous_state)
        return;

    switch (state) {
    case 0:
        func_084B98(actor, 5);
        state = 6;
        actor->timer = (float)(rand() % 30 + 60);
        transition->counter2 = 0;
        break;
    case 1:
        func_084B98(actor, 1);
        state = 8;
        transition->x = actor->position.x;
        transition->z = actor->position.z;
        transition->direction.x = actor->direction.x;
        transition->direction.y = actor->direction.y;
        transition->direction.z = actor->direction.z;
        transition->counter2 = 1;
        break;
    case 2:
        func_084AC8(actor, 0.0f, 5);
        break;
    case 3:
        func_084C98(actor, 6, 0.15f, 0, 1, 0.0f);
        actor->anim->speed = 2.0f;
        actor->timer = 12.0f;
        break;
    case 4:
        func_084C98(actor, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 5:
        transition->counter3 = 0;
        data->x = data->source->positions->x;
        data->z = data->source->positions->z;
        func_084C98(actor, 8, 0.15f, 0, 1, 0.0f);
        break;
    case 6:
        data->f1c = 0.0f;
        data->f24 = 0.0f;
        data->f20 = 0.0f;
        data->f08 = 0.0f;
        data->f0c = 0.0f;
        func_084C98(actor, 5, 0.15f, 0, 1, data->f1c);
        actor->timer = (float)(rand() % 30 + 60);
        break;
    case 7:
        func_084C98(actor, 6, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        data->f1c = 0.0f;
        data->f24 = 0.0f;
        data->f20 = 0.0f;
        data->f08 = 0.0f;
        data->f0c = 0.0f;
        func_084C98(actor, 1, 0.15f, 0, 1, data->f1c);
        break;
    case 9:
        func_084C98(actor, 8, 0.15f, 0, 1, 0.0f);
        func_18D600(actor, 3.0f, 5.0f, 1.57079637f);
        actor->timer = (float)(rand() % 60 + 90);
        transition->counter = 30;
        break;
    case 10:
        func_084C98(actor, 7, 0.15f, 0, 1, 0.0f);
        break;
    case 11:
        func_084C98(actor, 11, 0.15f, 0, 1, 0.0f);
        data->x = transition->x;
        data->z = transition->z;
        break;
    case 12:
        func_084C98(actor, 11, 0.15f, 0, 1, 0.0f);
        data = actor->data;
        func_08CF40(data->position_control, &position);
        data->x = position.x;
        data->z = position.z;
        actor->timer = (float)(rand() % 30 + 60);
        break;
    case 13:
        if (transition->index != 0xffff) {
            func_09D778(&D_0027E978[transition->table_index], transition->index);
            transition->index = 0xffff;
        }
        actor->flags |= 8;
        func_084C98(actor, 2, 0.15f, 0, 1, 0.0f);
        actor->anim->speed = 2.0f;
        break;
    case 14:
        func_084C98(actor, 4, 0.15f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}
