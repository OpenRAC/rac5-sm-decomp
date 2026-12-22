/* RAC5 role
 * Symbol: func_162010
 * Name: SetDroneMode
 * Kind: descriptive
 * Subsystem: Actors / Drone01
 * Confidence: high
 * Behavior: Puts a drone into a new mode and does nothing when it already
 *   has that mode. When it leaves mode 17 its collision proxy is registered
 *   again in the grid, at the position of its owner and with freshly built
 *   flags. Each mode then starts its own animation with a short blend; some
 *   also set a timer, a flag or a counter, take or give back a route of the
 *   leader, or set the goal on the ground plane to a path point or to a point
 *   3 units ahead. The mode is stored at +0x45.
 * Evidence: LEVEL_03_160490 is Drone01::activate and uses the same setup,
 *   state and proxy records; LEVEL_03_160860, the hit handler of the drone,
 *   calls this function with modes 0x13 and 0x15. func_07CB08 starts an
 *   animation by number, func_094EA0 registers a box in a grid of D_0024A578,
 *   and func_167F50 and func_1680C8 set and clear the use bit of a route
 *   entry. The names of the single modes are not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x162010; one complete USA placement
 */

/* LEVEL_03.REL:0x162010 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int shape_0C;
    int shape_10;
    int shape_14;
    char pad_18[0x34 - 0x18];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x3F - 0x8];
    unsigned char kind;
} Model;

typedef struct Drone Drone;

typedef struct {
    char pad_00[4];
    struct {
        char pad_00[0x10];
        Vec3 position;
    } *node;
} Link;

typedef struct {
    float goal_x;
    float goal_z;
    char pad_08[0x2C - 0x8];
    Drone *leader;
    char pad_30[0x40 - 0x30];
    Link *path;
} Setup;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char grid;
    Drone *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad_21;
    unsigned short flags;
} Proxy;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Route;

typedef struct {
    Route routes[1];
} RouteTable;

typedef struct {
    Proxy proxy;
    char pad_24[0x40 - 0x24];
    int route;
    char pad_44[0x58 - 0x44];
    int flag_58;
    char pad_5C[0x66 - 0x5C];
    unsigned char flag_66;
    unsigned char counter_67;
} State;

struct Drone {
    char pad_00[0x20];
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    float pad_3C;
    Model *model;
    unsigned char part;
    unsigned char mode;
    unsigned char byte_46;
    char pad_47[0x54 - 0x47];
    Setup *setup;
    State *state;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;
    char pad_68[0x70 - 0x68];
    float timer;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern Grid D_0024A578[];

extern void func_07CB08(Drone *drone, unsigned int animation, float blend, int a, int b, float start);
extern void func_094EA0(Grid *grid, unsigned short *handle, const Vec3 *low, const Vec3 *high, unsigned int flags);
extern void func_167F50(Drone *leader, int route);
extern void func_1680C8(Drone *leader, int route);

static __inline__ void Add(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ void SetGoal(Setup *setup, const Vec3 *position)
{
    setup->goal_x = position->x;
    setup->goal_z = position->z;
}

static __inline__ unsigned int ProxyFlags(Drone *drone)
{
    Part *part = &drone->model->parts[drone->part];
    unsigned int kept = drone->flags & 0x1420;
    unsigned int plain = kept | 1;
    unsigned int flags = kept | 0x81;

    if (part->shape_0C == 0)
        flags = plain;
    if (part->shape_10 != 0)
        flags |= 0x100;
    if (part->shape_14 != 0)
        flags |= 0x200;
    if (drone->model->kind == 1)
        flags |= 0x800;
    if ((drone->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void LinkProxy(Proxy *proxy, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    proxy->grid = grid;
    func_094EA0(&D_0024A578[grid], &proxy->handle, low, high, flags);
}

static __inline__ void Register(Proxy *proxy)
{
    Drone *owner = proxy->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    LinkProxy(proxy, proxy->next_grid, &low, &high, ProxyFlags(owner) | proxy->flags);
}

void func_162010(Drone *drone, int mode)
{
    Setup *setup = drone->setup;
    State *state = drone->state;

    if (drone->mode == mode)
        return;
    if (drone->mode == 17)
        Register(&state->proxy);
    switch (mode) {
    case 6:
        drone->flags |= 0x20;
        break;
    case 8:
        func_07CB08(drone, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        func_07CB08(drone, 9, 0.125f, 0, 1, 0.0f);
        func_167F50(setup->leader, state->route);
        break;
    case 11:
        drone->byte_46 = 0;
        if (state->flag_66 == 0) {
            state->counter_67 = 0;
            state->flag_66 = 1;
        }
        func_07CB08(drone, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        func_07CB08(drone, 6, 0.125f, 0, 1, 0.0f);
        drone->timer = 1.5f;
        break;
    case 13:
        state->flag_58 = 1;
        SetGoal(setup, &setup->path->node->position);
        func_07CB08(drone, 11, 0.125f, 0, 1, 0.0f);
        break;
    case 19:
        drone->timer = 0.0f;
        drone->flags |= 8;
        if (((RouteTable *)setup->leader->state)->routes[state->route].flags & 1)
            func_1680C8(setup->leader, state->route);
        func_07CB08(drone, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 20:
        drone->timer = 0.0f;
        func_07CB08(drone, 5, 0.125f, 0, 1, drone->timer);
        break;
    case 14:
        drone->timer = 3.0f;
        func_07CB08(drone, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 15:
        func_07CB08(drone, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 16:
        func_07CB08(drone, 0, 0.1f, 0, 1, 0.0f);
        break;
    case 18:
        setup->goal_x = drone->position.x + drone->forward.x * 3.0f;
        setup->goal_z = drone->position.z + drone->forward.z * 3.0f;
        func_07CB08(drone, 11, 0.125f, 0, 1, 0.0f);
        break;
    case 21:
        func_07CB08(drone, 2, 0.125f, 0, 1, 0.0f);
        break;
    }
    drone->mode = mode;
}
