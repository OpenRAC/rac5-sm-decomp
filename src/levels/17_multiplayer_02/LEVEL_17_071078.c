/* RAC5 role
 * Symbol: func_071078
 * Name: World_UpdateObjects
 * Kind: descriptive
 * Subsystem: Multiplayer / Object update
 * Confidence: high
 * Behavior: Updates and draws all object groups of the level. For each group
 *   it runs the class callback, then updates every active object that is near
 *   enough to a player and not paused, and steps the two-bit state of objects
 *   that are being removed, releasing those that reach zero. It then draws the
 *   active objects of every class with a draw callback once for each of the
 *   two players and runs the closing callback of each group. If the hero's
 *   float at 0x96C changed during the call it runs func_019760.
 * Evidence: D_001A7EA0 holds the group array and its count, func_111D38
 *   returns the squared distance to the nearer player, func_112478 returns a
 *   player by index and func_070058 releases an object. The group kinds of the
 *   0x242 mask that are skipped while D_0019779D is zero are not identified.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x071078; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x071078 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;
typedef struct Group Group;

typedef struct {
    void *hero;
    char *camera;
    int index;
} View;

typedef struct {
    char pad00[0x3C];
    int flags;
    char pad40[8];
    void (*updateGroup)(Group *group);
    char pad4C[0x14];
    void (*draw)(Object *object, float time, View *view);
    void (*finishGroup)(Group *group);
} Class;

typedef struct {
    char pad00[0x42];
    unsigned short users;
} Model;

struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    char pad44[0x20];
    int flags;
    char pad68[0xE];
    unsigned char range;
    char pad77[9];
};

struct Group {
    char pad00[0xC];
    Object *objects;
    Class *type;
    char pad14[8];
    void (*update)(Object *object, float time);
    char pad20[0x10];
    int count;
    char pad34[0xB];
    unsigned char kind;
    unsigned short active;
    unsigned short removed;
};

typedef struct {
    char pad00[0x34];
    Group *groups;
    int count;
} World;

typedef struct {
    char pad000[0x96C];
    float time;
} Hero;

extern unsigned char D_0019779D;
extern World *D_001A7EA0;
extern Hero D_001D5390;
extern int D_001E2254[1];
extern int D_001E2318[1];
extern int D_001E24A0[1];

extern char *func_000DD0(void);
extern void func_019760(void);
extern void func_037618(void *hero);
extern void func_070058(Object *object);
extern void func_075C60(void);
extern void *func_111D38(Vec3 *position, float *distance2);
extern void *func_112478(int index);

static __inline__ int IsPaused(Group *group)
{
    if (D_0019779D)
        return 0;
    return (1 << group->kind) & 0x242;
}

static __inline__ void SetState(Object *object, int state)
{
    int unused = (object->flags & 6) == 0;
    int ended = state == 0;

    if (unused != ended && object->model != 0) {
        if (ended)
            object->model->users--;
        else
            object->model->users++;
    }
    object->flags = (object->flags & ~6) | ((state & 3) << 1);
}

static __inline__ float HeroTime(Hero *hero)
{
    if (hero != 0)
        return hero->time;
    return 0.0f;
}

static __inline__ void UpdateObject(Group *group, Object *object, int flags, float time)
{
    if (object->range != 0) {
        float distance2;

        func_111D38(&object->position, &distance2);
        if (object->range * object->range < distance2)
            return;
    }
    if (!(flags & 0x10))
        group->update(object, time);
}

static __inline__ void UpdateGroup(Group *group, float time)
{
    Class *type = group->type;
    Object *object;
    Object *last;
    int left;
    unsigned int extra;

    if (type->updateGroup != 0)
        type->updateGroup(group);
    if (type->flags & 0x80)
        return;
    left = group->active + group->removed;
    if (left == 0)
        return;
    extra = IsPaused(group) ? 0x10 : 0;
    object = group->objects;
    last = object + group->count;
    for (; object != last; object++) {
        int flags = object->flags | extra;

        if (flags & 1) {
            UpdateObject(group, object, flags, time);
            if (--left == 0)
                return;
        } else if (flags & 6) {
            SetState(object, (((unsigned int)object->flags >> 1) & 3) - 1);
            if ((object->flags & 6) == 0)
                func_070058(object);
            if (--left == 0)
                return;
        }
    }
}

void func_071078(float time)
{
    Hero *hero;
    float lastTime;
    Group *group;
    Group *end;
    unsigned int index;

    if (D_001A7EA0 == 0)
        return;
    lastTime = HeroTime(&D_001D5390);
    func_075C60();
    D_001E2254[0] = 0;
    D_001E2318[0] = 0;
    D_001E24A0[0] = 0;
    group = D_001A7EA0->groups;
    end = group + D_001A7EA0->count;
    for (; group != end; group++) {
        UpdateGroup(group, time);
    }
    for (index = 0; index < 2; index++) {
        View view;
        Group *drawn;
        Group *drawnEnd;

        view.hero = func_112478(index);
        view.index = index;
        func_037618(view.hero);
        view.camera = func_000DD0();
        drawn = D_001A7EA0->groups;
        drawnEnd = drawn + D_001A7EA0->count;
        for (; drawn != drawnEnd; drawn++) {
            Class *type = drawn->type;
            Object *object;
            Object *last;

            if (type->draw == 0)
                continue;
            if (IsPaused(drawn))
                continue;
            object = drawn->objects;
            last = object + drawn->count;
            for (; object != last; object++) {
                if (object->flags & 1)
                    type->draw(object, time, &view);
            }
        }
    }
    {
        Group *finished = D_001A7EA0->groups;
        Group *last = finished + D_001A7EA0->count;

        for (; finished != last; finished++) {
            if (finished->type->finishGroup != 0)
                finished->type->finishGroup(finished);
        }
    }
    hero = &D_001D5390;
    func_037618(hero);
    if (hero != 0 && lastTime != hero->time)
        func_019760();
}
