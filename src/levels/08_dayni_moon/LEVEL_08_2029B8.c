/* RAC5 role
 * Symbol: func_2029B8
 * Name: UpdateAnimatedPieces
 * Kind: descriptive
 * Subsystem: Lightweight objects / Animation
 * Confidence: medium
 * Behavior: Per-frame update of the objects in the pools of a group. It
 *   first clears the list of animations in use. An object that lies farther
 *   behind the camera along z than its range leaves an effect, frees its
 *   animation and moves to the free list of its pool; state 3 frees it without
 *   an effect. State 1 starts the intro clip, state 2 starts the idle clip
 *   shortly before the intro ends, with a blend of 0.15 seconds. Every
 *   animation still in use is counted by its users and listed once, then each
 *   listed animation and the clip set are advanced.
 * Evidence: func_210120 starts a clip of the set D_003EB1A0 with a time and
 *   a speed, func_2102E0 repeats the current one, func_20F898 advances one
 *   animation and func_20FC10 walks the clips of the set. func_202960 frees
 *   the animation of an object and func_2032D0 spawns a record from another
 *   pool at its place. func_003480 returns the data at LEVEL_08:0x237DD4, the
 *   record that LEVEL_08:0x002708 resets as the camera.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2029B8; one complete USA placement
 */

/* LEVEL_08.REL:0x2029B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x14];
    float start;
    char pad18[4];
    float length;
} Clip;

typedef struct {
    Clip *clips;
    int count;
} ClipSet;

typedef struct {
    char pad00[8];
    float time;
    char pad0C[0x1C];
} Track;

typedef struct Animation {
    char pad00[0x18];
    int locked;
    char pad1C[0x40];
    Track tracks[2];
    char padAC[0x14];
    int current;
    char padC4[8];
    Clip *clip;
    char padD0[0x44];
    int users;
    struct Animation *next;
} Animation;

typedef struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[9];
    unsigned char state;
    char pad46[2];
    struct Object *next;
    Animation *animation;
    char pad50[0x18];
    float range;
} Object;

typedef struct {
    Object *used;
    Object *free;
} ObjectList;

typedef struct Pool {
    struct Pool *next;
    char pad04[8];
    ObjectList *list;
    int count;
} Pool;

typedef struct {
    char pad00[0x2C];
    float radius;
} Model;

typedef struct {
    char pad00[8];
    Pool *pools;
    char pad0C[0x10];
    Model *model;
    char pad20[0x1C];
    Animation *animations;
} Group;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Camera;

extern Clip D_003EAFA0;
extern Clip D_003EAFC0;
extern ClipSet D_003EB1A0;

extern Camera *func_003480(void);
extern void func_202960(Object *object);
extern void func_2032D0(Object *object, float radius);
extern void func_20F898(Animation *animation);
extern void func_20FC10(ClipSet *set);
extern int func_210120(ClipSet *set, Animation **animation, Clip *clip, float time, float speed);
extern void func_2102E0(int set, int *animation);

static __inline__ void ClearAnimations(Animation **list)
{
    Animation *animation;

    for (animation = *list; animation != 0; animation = animation->next) {
        animation->users = 0;
    }
    *list = 0;
}

static __inline__ void UseAnimation(Animation **list, Animation *animation)
{
    if (animation->users != 0) {
        animation->users++;
    } else {
        animation->users = 1;
        animation->next = *list;
        *list = animation;
    }
}

static __inline__ float GetTime(const Animation *animation)
{
    return animation->tracks[animation->current].time;
}

static __inline__ float GetStartTime(const Clip *clip, float offset)
{
    float time = clip->start + offset;

    if (time >= clip->length) {
        time -= clip->length;
    }
    return time;
}

static __inline__ unsigned char StartClip(ClipSet *set, Animation **animation, Clip *clip)
{
    float time = GetStartTime(clip, 0.15f);

    return func_210120(set, animation, clip, time, 1.0f);
}

static __inline__ void UpdateAnimation(Animation **list, ClipSet *set, Object *object, Animation **slot)
{
    Animation *animation = object->animation;

    if (animation->clip != 0 && animation->locked == 0) {
        func_2102E0((int)set, (int *)slot);
        animation = object->animation;
    }
    UseAnimation(list, animation);
}

static __inline__ void Unlink(ObjectList *list, Object *previous, Object *object, Object *next)
{
    if (previous != 0) {
        previous->next = next;
    } else {
        list->used = next;
    }
    object->next = list->free;
    list->free = object;
}

void func_2029B8(Group *group)
{
    float z = func_003480()->position.z;
    Clip *idle = &D_003EAFA0;
    Pool *pool;
    Animation *animation;

    ClearAnimations(&group->animations);
    for (pool = group->pools; pool != 0; pool = pool->next) {
        ObjectList *list = pool->list;
        Object *object = list->used;
        Object *previous = 0;
        Object *next;
        int count = pool->count;
        const Clip *intro = &D_003EAFC0;

        for (; object != 0; object = next) {
            Animation **slot = &object->animation;

            next = object->next;
            if (z - object->position.z >= object->range) {
                func_2032D0(object, group->model->radius);
                func_202960(object);
                Unlink(list, previous, object, next);
                count--;
                continue;
            }
            switch (object->state) {
            case 1:
                if (func_210120(&D_003EB1A0, slot, &D_003EAFC0, 0.0f, 1.0f)) {
                    object->state = 2;
                }
                break;
            case 2:
                if (GetTime(object->animation) + 0.033333335f >= intro->length - 0.15f && object->animation->clip == 0) {
                    if (StartClip(&D_003EB1A0, slot, idle)) {
                        object->state = 0;
                    }
                }
                break;
            case 3:
                func_202960(object);
                Unlink(list, previous, object, next);
                count--;
                continue;
            }
            if (object->animation != 0) {
                UpdateAnimation(&group->animations, &D_003EB1A0, object, slot);
            }
            previous = object;
        }
        pool->count = count;
    }
    for (animation = group->animations; animation != 0; animation = animation->next) {
        func_20F898(animation);
    }
    func_20FC10(&D_003EB1A0);
}
