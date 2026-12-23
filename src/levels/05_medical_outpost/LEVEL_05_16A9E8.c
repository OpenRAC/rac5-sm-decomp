/* RAC5 role
 * Symbol: func_16A9E8
 * Name: SetCreatureState
 * Kind: descriptive
 * Subsystem: Actors / State
 * Confidence: medium
 * Behavior: Puts a creature in a new state from 7 to 18 and starts what the
 *   state needs: an animation with a random or zero start time, a target point
 *   of its path, a hover height, a random sway period with an optional sound,
 *   or removal from its linked list with changed flags. A request for the
 *   current state does nothing. Returns nothing.
 * Evidence: func_07A398, func_07A1C8 and func_07A298 start or pose
 *   animations, func_07E070 plays the sound held at D_001F6AA8, func_15FC28
 *   and func_15FDA0 work on the member index of the group, and D_001F6A70
 *   supplies the limits of the random period. The creature type and the names
 *   of the states are not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16A9E8; one complete USA placement
 */

/* LEVEL_05.REL:0x16A9E8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[4];
    Vec4 *points;
} Path;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Member;

typedef struct {
    char pad_00[0x58];
    Member *members;
} Group;

typedef struct {
    char pad_00[0x14];
    Path *path;
    char pad_18[0x14];
    Group *group;
} Setup;

typedef struct Link {
    struct Link *next;
    char pad_04[8];
    unsigned short flags;
    char pad_0E[6];
    struct Link *previous;
} Link;

typedef struct {
    float period;
    float elapsed;
    float angle;
    unsigned char ready;
} Sway;

typedef struct {
    Link link;
    float height;
    char pad_1C[0x64];
    Sway sway;
    unsigned char member;
    char pad_91;
    unsigned char point;
    unsigned char moving;
} State;

typedef struct {
    char pad_00[8];
    float speed;
} Animation;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    unsigned char mode;
    char pad_47;
    Animation *animation;
    char pad_4C[8];
    Setup *setup;
    State *data;
    char pad_5C[8];
    int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
    char pad_74[4];
    unsigned int control;
} Creature;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad_00[0x2C];
    float period_max;
    float period_min;
} Settings;

extern Settings D_001F6A70;
extern struct {
    Sound *value;
} D_001F6AA8;

extern int rand(void);
extern float func_07A098(Creature *o, unsigned int animation);
extern void func_07A398(Creature *o, unsigned int animation, float blend, int a, int b, float start);
extern void func_16BCB8(Creature *o, Vec4 *target);
extern void func_15FC28(Group *group, int member);
extern Vec4 *func_0198F0(void);
extern void func_16BC90(Creature *o, Vec4 *target);
extern void func_16B728(Creature *o, Vec4 *target);
extern void func_15FDA0(Group *group, int member);
extern void func_07A1C8(Creature *o, float time, unsigned int animation);
extern void func_07E070(Creature *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern float func_07A298(Creature *o, unsigned int animation);

static __inline__ float Random(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Copy(Vec4 *to, const Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void ResetSway(Sway *sway)
{
    sway->elapsed = 0.0f;
    sway->ready = 0;
    sway->period = Random(D_001F6A70.period_min, D_001F6A70.period_max);
    sway->angle = 3.1415927f;
}

static __inline__ int IsActive(Group *group, int member)
{
    Member *m = &group->members[member];

    return m->flags & 1;
}

static __inline__ void Unlink(Link *link)
{
    if (link->previous) {
        link->previous->next = link->next;
        if (link->next)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void func_16A9E8(Creature *o, int state)
{
    Setup *setup = o->setup;
    State *data = o->data;
    Vec4 target;

    if (o->state == state)
        return;
    switch (state) {
    case 7:
        func_07A398(o, 0, 0.125f, 0, 1, Random(0.0f, func_07A098(o, 0)));
        break;
    case 8:
        data->moving = 1;
        func_07A398(o, 3, 0.125f, 0, 1, 0.0f);
        Copy(&target, &setup->path->points[data->point]);
        func_16BCB8(o, &target);
        break;
    case 9:
        func_15FC28(setup->group, data->member);
        data->height = func_0198F0()->y + 0.75f;
        func_16BC90(o, &target);
        func_16B728(o, &target);
        func_07A398(o, 3, 0.125f, 0, 1, 0.0f);
        o->mode = 0;
        break;
    case 10:
        if (IsActive(setup->group, data->member))
            func_15FDA0(setup->group, data->member);
        o->mode = 0;
        func_07A398(o, 1, Random(0.125f, 0.5f), 0, 1, 0.0f);
        break;
    case 11:
        func_07A1C8(o, 0.0f, 0);
        o->flags &= ~0x20;
        ResetSway(&data->sway);
        if (D_001F6AA8.value) {
            Sound *sound = D_001F6AA8.value;

            func_07E070(o, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
        }
        break;
    case 12:
        Unlink(&data->link);
        ResetSway(&data->sway);
        break;
    case 13:
        o->color = 0xFFFFFF;
        o->flags |= 0xC00;
        Unlink(&data->link);
        func_07A1C8(o, 0.0f, 0);
        o->control &= 0xFFF0FFFF;
        data->link.flags |= 8;
        break;
    case 14:
        o->timer = 0.0f;
        o->mode = 0;
        o->color = 0xFFFFFFFF;
        o->flags |= 0x408;
        o->flags &= ~0x800;
        func_07A398(o, 4, 0.125f, 0, 1, o->timer);
        break;
    case 15:
        func_07A298(o, 2);
        o->mode = 0;
        /* fall through */
    case 16:
        o->timer = 0.0f;
        break;
    case 17:
        func_07A1C8(o, 0.0f, 7);
        o->animation->speed = 1.0f;
        break;
    case 18:
        o->flags &= ~0x800;
        func_07A398(o, 8, 0.125f, 0, 1, 0.0f);
        break;
    }
    o->state = state;
}
