/* RAC5 role
 * Symbol: func_1EDA50
 * Name: SetRobotState
 * Kind: descriptive
 * Subsystem: Enemies / Robots
 * Confidence: medium
 * Behavior: Changes the behavior state of a robot enemy. It does nothing if
 *   the state is already set; otherwise it clears a flag and, depending on the
 *   new state, starts an animation, sets a timer, a movement speed or a new
 *   target point, and stores the state byte. One state first tests from two
 *   points beside the body whether the target can be seen, and falls back to
 *   another state when it cannot.
 * Evidence: The callers are the update of TMRobotTorsoA and its helpers.
 *   func_07CB08 starts an animation with a blend time, func_026C18 is the
 *   accepted line test, func_124060 moves a point by the object's matrix, and
 *   func_1EE920 picks a random point around the object. What each numeric
 *   state stands for is unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1EDA50; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1EDA50 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    char pad_00[8];
    unsigned short flags;
    char pad_0A[6];
} Link;

typedef struct {
    char pad_00[0x64];
    Link *links;
} LinkList;

typedef struct {
    char pad_00[0x10];
    Vec4 position;
} Node;

typedef struct {
    char pad_00[4];
    Node *node;
} Route;

typedef struct {
    Vec2 target;
    float x_rate;
    float z_rate;
    char pad_10[0xC];
    float turn;
    float turn_rate;
    float speed;
    char pad_28[8];
    int running;
    char pad_34[0x14];
    Route *route;
    float limit;
    unsigned char armed;
} Walker;

typedef struct {
    unsigned short link;
    unsigned char pad_02;
    unsigned char list;
    char pad_04[0x50];
    Vec4 aim;
    char pad_64[0x15];
    unsigned char previous;
    char pad_7A;
    unsigned char returning;
    unsigned char shots;
} Robot;

typedef struct {
    char pad_00[8];
    float speed;
} Animation;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 facing;
    Vec4 position;
    char pad_40[5];
    unsigned char state;
    unsigned char step;
    char pad_47;
    Animation *animation;
    char pad_4C[8];
    Walker *walker;
    Robot *robot;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
} Object;

extern LinkList D_0024A578[];

extern int rand(void);
extern float func_014758(void);
extern void func_01A088(Vec4 *out);
extern void func_01A0B0(Vec4 *out);
extern int func_026C18(Vec4 *from, Vec4 *to);
extern int func_030720(Walker *walker, Vec4 *position, int flag);
extern float func_07C808(Object *o, unsigned int animation);
extern void func_07C938(Object *o, float time, unsigned int animation);
extern void func_07CB08(Object *o, unsigned int animation, float blend, int c, int d, float start);
extern void func_124060(Vec4 *out, Object *matrix, Vec4 *v);
extern void func_1EE920(float low, float high, Object *o, Vec4 *out);

static __inline__ void Play(Object *o, unsigned int animation, float blend, float start)
{
    func_07CB08(o, animation, blend, 0, 1, start);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.656613e-10f);
}

static __inline__ void Set3(Vec4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void SetTarget(Walker *walker, Vec4 *position)
{
    walker->target.x = position->x;
    walker->target.z = position->z;
}

static __inline__ void SetIgnored(Robot *robot)
{
    if (robot->link != 0xFFFF) {
        Link *link = D_0024A578[robot->list].links + robot->link;
        link->flags |= 8;
    }
}

static __inline__ void ClearIgnored(Robot *robot)
{
    if (robot->link != 0xFFFF) {
        Link *link = D_0024A578[robot->list].links + robot->link;
        link->flags &= 0xFFF7;
    }
}

static __inline__ int CanSee(Robot *robot, Vec4 *from, Vec4 *to)
{
    int clear;

    SetIgnored(robot);
    clear = func_026C18(from, to);
    ClearIgnored(robot);
    return clear;
}

void func_1EDA50(Object *o, int state)
{
    Vec4 point;
    Vec4 target;
    Vec4 position;
    Walker *walker;
    Robot *robot;

    walker = o->walker;
    robot = o->robot;
    if (state == o->state)
        return;
    o->flags &= ~0x800;
    switch (state) {
    case 11:
        func_07C938(o, 0.0f, 6);
        break;
    case 8:
        robot->previous = o->state;
        if (walker->armed != 0)
            func_07C938(o, func_07C808(o, 16), 16);
        else
            func_07C938(o, func_07C808(o, 15), 15);
        break;
    case 9:
        walker->limit *= 1.5f;
        if (walker->running != 0)
            o->animation->speed = 2.0f;
        if (walker->armed != 0)
            Play(o, 9, 0.125f, 0.0f);
        else
            Play(o, 8, 0.125f, 0.0f);
        break;
    case 12:
        Play(o, 4, 0.125f, 0.0f);
        break;
    case 13:
        walker->limit *= 1.5f;
        Play(o, 14, 0.125f, 0.0f);
        o->animation->speed = RandomRange(0.8f, 1.2f);
        break;
    case 14:
        Play(o, 5, 0.05f, 0.0f);
        break;
    case 16:
        Set3(&point, -0.608f, 1.304f, 1.149f);
        func_124060(&point, o, &point);
        func_01A088(&target);
        target.y += 0.6f;
        if ((unsigned char)CanSee(robot, &point, &target) != 0) {
            Set3(&point, 0.588f, 1.274f, 1.149f);
            func_124060(&point, o, &point);
            if ((unsigned char)CanSee(robot, &point, &target) != 0) {
                Play(o, 0, 0.125f, 0.0f);
                break;
            }
        }
        o->state = 16;
        func_1EDA50(o, 18);
        return;
    case 17:
        func_01A0B0(&robot->aim);
        robot->aim.y = func_014758() + 0.6f;
        robot->shots = 0;
        Play(o, 1, 0.125f, 0.0f);
        break;
    case 19:
        Play(o, 2, 0.125f, 0.0f);
        o->animation->speed = 1.5f;
        break;
    case 18:
        func_1EE920(2.5f, 4.0f, o, &point);
        SetTarget(walker, &point);
        o->timer = 1.0f;
        Play(o, 5, 0.125f, 0.0f);
        break;
    case 20:
        o->step = 0;
        Play(o, 7, 0.125f, 0.0f);
        break;
    case 21:
        Play(o, 17, 0.125f, 0.0f);
        o->timer = 2.0f;
        break;
    case 22:
        robot->returning = 1;
        SetTarget(walker, &walker->route->node->position);
        Play(o, 6, 0.125f, 0.0f);
        break;
    case 23:
        if (o->state != 8)
            Play(o, 12, 0.125f, 0.0f);
        break;
    case 24:
        o->flags |= 8;
        if (rand() & 1)
            Play(o, 11, 0.125f, 0.0f);
        else
            Play(o, 10, 0.125f, 0.0f);
        break;
    case 25:
        o->timer = 3.0f;
        Play(o, 4, 0.125f, 0.0f);
        break;
    case 26:
        Play(o, 5, 0.125f, 0.0f);
        break;
    case 27:
        Play(o, 6, 0.125f, 0.0f);
        break;
    case 28:
        Play(o, 6, 0.125f, 0.0f);
        break;
    case 29:
        walker->speed = 0.033333335f;
        Play(o, 19, 0.5f, 0.0f);
        break;
    case 30:
        Play(o, 20, 0.1f, 0.0f);
        break;
    case 31:
        Play(o, 0, 0.125f, 0.0f);
        break;
    case 32:
        robot->shots = 0;
        walker->turn = 0.0f;
        walker->speed = 0.0f;
        walker->turn_rate = 0.0f;
        walker->x_rate = 0.0f;
        walker->z_rate = 0.0f;
        point.x = o->facing.x * -3.0f;
        point.y = o->facing.z * -3.0f;
        Copy4(&position, &o->position);
        position.x += point.x;
        position.z += point.y;
        func_030720(walker, &position, 1);
        SetTarget(walker, &position);
        o->timer = 0.0f;
        Play(o, 1, 0.125f, o->timer);
        break;
    }
    o->state = state;
}
