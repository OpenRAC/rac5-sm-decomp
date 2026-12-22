/* RAC5 role
 * Symbol: func_1CA5A8
 * Name: SetObjectState
 * Kind: descriptive
 * Subsystem: Object states
 * Confidence: medium
 * Behavior: Does nothing when the object is already in the requested state,
 *   except for state 1. State 2 chooses a point four units away in a random
 *   direction in the plane of two basis rows, adds the object position and
 *   stores it as the goal. State 7 sets a flag and the word at +0x68 and
 *   removes the object extra record from a linked list. States 1, 3 and 7
 *   clear five motion values and, when a model is set, rebuild the transform
 *   at +0xAC. Each known state also calls func_07A398 with a value for the new
 *   state.
 * Evidence: The state byte is at +0x45 and the extra record at +0x58.
 *   func_121648 is the accepted product of a two-component vector and two
 *   matrix rows, and func_123B00 the accepted product of two transforms. The
 *   meaning of the numbered states is not shown in this body.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1CA5A8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1CA5A8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Slot {
    struct Slot *next;
    char pad_04[0x10];
    struct Slot *prev;
} Slot;

typedef struct {
    float basis[9];
    char pad_24[8];
    float speed;
    float turn;
    float drift[3];
} Motion;

typedef struct {
    int pad_00;
    Slot slot;
    Motion motion;
    char pad_5C[4];
    Vec3 goal;
    char pad_6C[0xC];
    int model;
    char pad_7C[0x30];
    float transform[12];
} Extra;

typedef struct {
    float matrix[12];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0x12];
    Extra *extra;
    char pad_5C[8];
    unsigned int flags;
    unsigned int timer;
} Object;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float m[16];
} Matrix;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void func_121648(Vec3 *out, float *basis, Vec2 *v);
extern void func_07A398(Object *object, int animation, int a, int b, float blend, float time);
extern void func_122278(Matrix *out, int model, int part);
extern void func_123B00(float *out, Object *a, Matrix *b);

static __inline__ void AddTo(Vec3 *d, const Vec3 *v)
{
    d->x += v->x;
    d->y += v->y;
    d->z += v->z;
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.65661287307739257812e-10f;
}

static __inline__ int RandomBits(void)
{
    return rand() >> 30;
}

static __inline__ void Unlink(Slot *slot)
{
    if (slot->prev != 0) {
        slot->prev->next = slot->next;
        if (slot->next != 0) {
            slot->next->prev = slot->prev;
        }
        slot->prev = 0;
    }
}

static __inline__ void Stop(Motion *motion)
{
    motion->drift[0] = 0.0f;
    motion->drift[1] = 0.0f;
    motion->drift[2] = 0.0f;
    motion->speed = 0.0f;
    motion->turn = 0.0f;
}

static __inline__ void ModelMatrix(Matrix *out, int model)
{
    func_122278(out, model, 0);
}

static __inline__ void Restart(Object *object, Extra *extra)
{
    Matrix matrix;

    Stop(&extra->motion);
    if (extra->model != 0) {
        Matrix *m = &matrix;

        ModelMatrix(m, extra->model);
        func_123B00(extra->transform, object, m);
    }
}

static __inline__ void PickGoal(Object *object, Extra *extra)
{
    Vec2 offset;
    float angle;

    angle = RandomUnit() * 2.0f * 3.14159274101257324219f;
    offset.x = cosf(angle);
    offset.y = sinf(angle);
    offset.x = offset.x * 4.0f;
    offset.y = offset.y * 4.0f;
    func_121648(&extra->goal, extra->motion.basis, &offset);
    AddTo(&extra->goal, &object->position);
}

void func_1CA5A8(Object *object, unsigned char state)
{
    Extra *extra;

    if (object->state == state && state != 1) {
        return;
    }
    extra = object->extra;
    switch (state) {
    case 2:
        PickGoal(object, extra);
        object->state = state;
        func_07A398(object, 2, 0, 1, 0.1f, 0.0f);
        break;
    case 7:
        object->state = state;
        object->flags |= 0x40;
        object->timer = 0xFFFFFFFF;
        Unlink(&extra->slot);
        func_07A398(object, RandomBits() == 0, 0, 1, 0.1f, 0.0f);
        Restart(object, extra);
        break;
    case 3:
        object->state = state;
        func_07A398(object, 3, 0, 1, 0.1f, 0.0f);
        Restart(object, extra);
        break;
    case 1:
        object->state = state;
        func_07A398(object, RandomBits() == 0 ? state : 0, 0, 1, 0.1f, 0.0f);
        Restart(object, extra);
        break;
    default:
        object->state = state;
        break;
    }
}
