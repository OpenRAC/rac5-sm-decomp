/* RAC5 role
 * Symbol: func_1394D0
 * Name: SetCreatureState
 * Kind: descriptive
 * Subsystem: Actors / Creature states
 * Confidence: medium
 * Behavior: Changes the state byte of a creature from the given old state to
 *   a new one and does nothing when both are equal. Leaving the states 11 to
 *   14 frees its slot at the target unless the new state is one of them, and
 *   leaving 13 also stores a delay scaled by the difficulty. In most cases
 *   five movement words are cleared. The new state then starts its animation
 *   and sets its timer, a random animation speed, a slot request, the position
 *   from the path or the hit flags; state 0 is replaced by 4. The old state is
 *   kept at 0x6F.
 * Evidence: The callers pass the current state byte at 0x45 and the new
 *   state, and use 0x19 when the creature dies. func_06FCA8 starts an
 *   animation, func_14AAC8 and func_14AD70 take and release a slot, and
 *   func_086440 removes a collision entry of the pool D_001DE3F8. The names of
 *   the states and the class are not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1394D0; one complete USA placement
 */

/* LEVEL_16.REL:0x1394D0 */
typedef struct Object Object;
typedef struct Slots Slots;
typedef struct Path Path;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    char pad00[8];
    float speed;
} Animation;

typedef struct {
    float x;
    float z;
    int field08;
    int field0C;
    char pad10[0xC];
    int field1C;
    int field20;
    int field24;
    char pad28[4];
    Path *path;
    Slots *slots;
} Mover;

typedef struct {
    char pad00[0x10];
    unsigned short handle;
    char pad12;
    unsigned char pool;
    char pad14[0x3C];
    int timer;
    int fuse;
    char pad58[0x15];
    unsigned char waiting;
    char pad6E;
    unsigned char last;
    unsigned char slot;
    char pad71;
    unsigned char field72;
} Data;

struct Object {
    char pad00[0x45];
    unsigned char state;
    char pad46[2];
    Animation *animation;
    char pad4C[8];
    Mover *mover;
    Data *data;
    char pad5C[8];
    unsigned int flags;
};

extern Pool D_001DE3F8[];

extern int rand(void);
extern float func_024960(void);
extern void func_06FBD0(Object *object, float time, unsigned int index);
extern void func_06FCA8(Object *object, unsigned int index, float blend, int a, int b, float rate);
extern int func_06FDC0(Object *object);
extern void func_076BB8(Path *path, Vec4 *out);
extern void func_086440(Pool *pool, unsigned int handle);
extern int func_139FE0(void);
extern void func_14AAC8(Slots *slots, int slot);
extern void func_14AD70(Slots *slots, int slot);

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_086440(pool, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ float RandomBetween(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ int RandomFrom(int base, int count)
{
    return rand() % count + base;
}

static __inline__ void Stop(Mover *mover)
{
    mover->field1C = 0;
    mover->field24 = 0;
    mover->field20 = 0;
    mover->field08 = 0;
    mover->field0C = 0;
}

void func_1394D0(Object *object, unsigned char old, unsigned char state)
{
    Mover *mover = object->mover;
    Data *data = object->data;
    Vec4 position;

    if (old == state)
        return;
    if (state != 13)
        data->field72 = 0;
    switch (old) {
    case 13:
        data->fuse = (int)(func_024960() * 15.0f);
    case 11:
    case 12:
    case 14:
        if (state != 13 && state != 14 && state != 11 && state != 12) {
            if (mover->slots != 0)
                func_14AD70(mover->slots, data->slot);
        }
        break;
    }
    if ((old != 11 && state != 12) || (state != 11 && old != 12))
        Stop(mover);
    switch (state) {
    case 0:
        func_06FBD0(object, 0.0f, 6);
        state = 4;
        data->timer = func_139FE0();
        data->waiting = 1;
        break;
    case 4:
        func_06FCA8(object, 6, 0.15000000596046448f, 0, 1, 0.0f);
        data->timer = func_139FE0();
        data->waiting = 1;
        break;
    case 5:
    case 9:
        func_06FCA8(object, 15, 0.15000000596046448f, 0, 1, 0.0f);
        data->waiting = 0;
        break;
    case 6:
    case 10:
        func_06FCA8(object, 11, 0.15000000596046448f, 0, 1, 0.0f);
        object->animation->speed = RandomBetween(0.6000000238418579f, 1.399999976158142f);
        break;
    case 22:
        func_06FCA8(object, 6, 0.15000000596046448f, 0, 1, 0.0f);
        data->timer = RandomFrom(120, 60);
        break;
    case 11:
        if (mover->slots != 0)
            func_14AAC8(mover->slots, data->slot);
        if (func_06FDC0(object) != 15)
            func_06FCA8(object, 15, 0.15000000596046448f, 0, 1, 0.0f);
        break;
    case 13:
        data->timer = 0;
        func_06FCA8(object, 0, 0.15000000596046448f, 0, 1, 0.0f);
        break;
    case 15:
        func_06FCA8(object, 18, 0.15000000596046448f, 0, 1, 0.0f);
        func_076BB8(mover->path, &position);
        mover->x = position.x;
        mover->z = position.z;
        break;
    case 25:
        object->flags |= 8;
        Release(&D_001DE3F8[data->pool], &data->handle);
        func_06FCA8(object, 3, 0.15000000596046448f, 0, 1, 0.0f);
        break;
    case 26:
        func_06FCA8(object, 4, 0.15000000596046448f, 0, 1, 0.0f);
        break;
    case 14:
        func_06FCA8(object, 1, 0.15000000596046448f, 0, 1, 0.0f);
        break;
    case 23:
        data->timer = rand() % 30 + 90;
        func_06FCA8(object, 18, 0.15000000596046448f, 0, 1, 0.0f);
        break;
    case 24:
        func_06FCA8(object, 5, 0.15000000596046448f, 0, 1, 0.0f);
        break;
    }
    data->last = old;
    object->state = state;
}
