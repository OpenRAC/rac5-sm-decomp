/* RAC5 role
 * Symbol: func_1814D8
 * Name: UpdateLevel9Platform
 * Kind: descriptive
 * Subsystem: Level objects / Platform
 * Confidence: high
 * Behavior: Per-frame update of a moving platform with eight states. At the
 *   start it wakes or freezes the objects of its lower and upper groups
 *   depending on a saved progress flag. It then waits for the hero in the
 *   lower volume, moves the platform and the lower objects, releases the next
 *   group when the hero enters the upper volume, records the progress and
 *   afterwards rides up or down on demand, depending on the height of the hero
 *   and on whether the hero stands on it.
 * Evidence: The class callback table names this function
 *   Lvl09Platform::update; func_181B50 moves the platform and reports its
 *   arrival, func_0810E8 tests the volumes, func_026410 and func_026488 read
 *   and set progress byte 0x2E, and D_0021CBF4 is compared with the platform
 *   as the object under the hero. The exact meaning of the object flags 0x20
 *   and 0x400 is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1814D8; one complete USA placement
 */

/* LEVEL_09.REL:0x1814D8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct {
    char pad00[0x28];
    void (*update)(Object *object);
} Methods;

typedef struct {
    char pad00[0x10];
    Methods *methods;
} Model;

typedef struct {
    Object *members[8];
    unsigned char pad20;
    unsigned char count;
} Group;

typedef struct {
    char pad00[0x54];
    Group *group;
    char pad58[0xC];
    int flags;
} Spawner;

typedef struct {
    void *upperVolume;
    void *lowerVolume;
    Spawner *lower;
    Spawner *upper;
    Object *lowerDoor;
    Object *upperDoor;
} Params;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Model *model;
    char pad44;
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    Params *params;
    char pad58[0xC];
    int flags;
    char pad68[8];
    float timer;
};

extern Object *D_0021CBF4;

extern void func_019710(Vec4 *position);
extern const Vec4 *func_019740(void);
extern unsigned int func_026410(int index, unsigned char mask);
extern void func_026488(int index, unsigned char set, unsigned char clear);
extern void func_079108(Object *object, int notify);
extern int func_0810E8(void *volume, const Vec4 *position);
extern int func_181B50(Object *object, int up);

static __inline__ unsigned int GetCount(Spawner **slot)
{
    return (*slot)->group->count;
}

static __inline__ const unsigned int *Max(const unsigned int *a, const unsigned int *b)
{
    return *b < *a ? a : b;
}

static __inline__ Object *GetMember(Spawner **slot, unsigned char index)
{
    Object *object = (*slot)->group->members[index];

    return (object->flags & 1) ? object : 0;
}

static __inline__ void Wake(Object *object)
{
    if (object) {
        object->flags |= 0x20000;
        func_079108(object, 0);
    }
}

static __inline__ void Freeze(Object *object)
{
    if (object) {
        object->flags |= 0x20;
        object->flags |= 0x400;
    }
}

static __inline__ void Release(Object *object)
{
    if (object) {
        object->flags &= ~0x20;
        object->flags &= ~0x400;
    }
}

static __inline__ void Lift(Object *member, const Object *platform)
{
    if (member) {
        member->position.y = platform->position.y;
        if (member->model->methods->update)
            member->model->methods->update(member);
    }
}

static __inline__ void SetState(Object *object, int state)
{
    object->timer = 0.0f;
    object->phase = 0;
    object->state = state;
}

void func_1814D8(Object *object)
{
    Params *params = object->params;
    int state = object->state;

    if (state == 0) {
        unsigned int lower = GetCount(&params->lower);
        unsigned int upper = GetCount(&params->upper);
        unsigned int count = *Max(&lower, &upper);

        if (func_026410(0x2E, 0xFF)) {
            unsigned int i;

            for (i = 0; i < count; i++) {
                if (i < lower)
                    Wake(GetMember(&params->lower, i));
                if (i < upper)
                    Wake(GetMember(&params->upper, i));
            }
            object->state = 5;
        } else {
            unsigned int i;

            for (i = 0; i < count; i++) {
                if (i < lower)
                    Freeze(GetMember(&params->lower, i));
                if (i < upper)
                    Freeze(GetMember(&params->upper, i));
            }
            object->state = 1;
        }
    } else if (state == 1) {
        if (func_0810E8(params->lowerVolume, func_019740())) {
            unsigned int i;

            for (i = 0; i < GetCount(&params->lower); i++)
                Release(GetMember(&params->lower, i));
            SetState(object, 2);
        }
    } else if (state == 2) {
        if (object->phase == 0) {
            if (func_181B50(object, 0)) {
                object->phase = 1;
                params->lowerDoor->flags &= ~0x10;
            } else {
                unsigned int i;

                for (i = 0; i < GetCount(&params->lower); i++)
                    Lift(GetMember(&params->lower, i), object);
            }
        } else if (object->phase == 1) {
            if (!(params->lower->flags & 1))
                SetState(object, 3);
        }
    } else if (state == 3) {
        if (object->phase == 0) {
            if (!func_0810E8(params->upperVolume, func_019740()))
                object->phase = 1;
        } else {
            if (func_0810E8(params->upperVolume, func_019740())) {
                object->phase = 0;
            } else if (func_181B50(object, 1)) {
                unsigned int i;

                for (i = 0; i < GetCount(&params->upper); i++)
                    Release(GetMember(&params->upper, i));
                SetState(object, 4);
            }
        }
    } else if (state == 4) {
        if (object->phase == 0) {
            if (func_181B50(object, 0)) {
                object->phase = 1;
                params->upperDoor->flags &= ~0x10;
            } else {
                unsigned int i;

                for (i = 0; i < GetCount(&params->upper); i++)
                    Lift(GetMember(&params->upper, i), object);
            }
        } else if (object->phase == 1) {
            if (!(params->upper->flags & 1)) {
                func_026488(0x2E, 1, 0xFF);
                object->phase = 0;
                object->state = 5;
            }
        }
    } else if (state == 5) {
        Vec4 position;

        func_019710(&position);
        if (position.y <= 10.0f) {
            if (object->phase == 0) {
                if (D_0021CBF4 == object) {
                    object->timer = 0.0f;
                    object->state = 6;
                }
            } else {
                object->timer = 0.0f;
                object->state = 7;
            }
        } else if (position.y >= 10.0f) {
            if (object->phase == 1) {
                if (D_0021CBF4 == object) {
                    object->timer = 0.0f;
                    object->state = 7;
                }
            } else {
                object->timer = 0.0f;
                object->state = 6;
            }
        }
    } else if (state == 7) {
        func_181B50(object, 0);
        if (object->timer >= 2.0f)
            object->state = 5;
    } else if (state == 6) {
        func_181B50(object, 1);
        if (object->timer >= 2.0f)
            object->state = 5;
    }
}
