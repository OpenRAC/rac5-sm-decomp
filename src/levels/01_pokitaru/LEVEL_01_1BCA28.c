/* RAC5 role
 * Symbol: func_1BCA28
 * Name: TMRobotTorsoB_update
 * Kind: inferred
 * Subsystem: Gameplay / Robot enemies
 * Confidence: high
 * Behavior: Per-frame update of the robot torso enemy. It reads the camera
 *   or hero point, runs the behavior of the current state out of 33 (route
 *   walking, turning, idling, shooting, melee contact, returning to the
 *   anchor, evading) and enters new states through func_1BDD40. Afterwards it
 *   reports the move to the moby class, keeps a falling robot above the ground
 *   or above the height -5 and lets func_1BE698 spawn its smoke.
 * Evidence: The class callback table config/levels/class_callbacks.tsv names
 *   LEVEL_01 + 0x1BCA28 as TMRobotTorsoB update. The state byte at 0x45
 *   selects from the table at 0x228B80, func_1BDD40 sets that byte, and the
 *   timer at 0x70 is lowered by the float argument. The meaning of single
 *   states is inferred from the helpers that they call.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1BCA28; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1BCA28 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    unsigned char walk;
    unsigned char run;
    unsigned char stop;
    unsigned char turn;
} Gait;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    Spring move;
    Spring turn;
    float speed;
    float slow;
} MoveTuning;

typedef struct {
    int header[8];
    float values[1][4][4];
} DamageTable;

typedef struct {
    unsigned short index;
    char pad02;
    unsigned char group;
} Handle;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0x0C];
    unsigned short count;
} Route;

typedef struct {
    Vec2 goal;
    float turnX;
    float turnZ;
    void *checker;
    char pad14[8];
    float speed;
    float acceleration;
    int turn;
} Path;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Spawner;

typedef struct Moby Moby;

typedef struct {
    Spawner *spawner;
    Path path;
    unsigned char pad2C;
    unsigned char ground;
    char pad2E[6];
    void *volume;
    char pad38[8];
    Route *route;
    float range;
    Moby *link;
    char pad4C[4];
    Route *targets;
    char pad54[6];
    unsigned char falls;
    char pad5B;
    unsigned char step;
} Config;

typedef struct {
    Handle handle;
    char pad04[0x20];
    Vec2 anchor;
    Vec2 anchorTurn;
    Vec4 look;
    Vec4 eye;
    char pad54[0x20];
    int delay;
    unsigned char slot;
    unsigned char point;
    unsigned char arrivalState;
    unsigned char lookState;
} Data;

typedef struct {
    char pad00[0x28];
    void (*moved)(Moby *moby);
} Methods;

typedef struct {
    char pad00[0x10];
    Methods *methods;
} Class;

struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    Class *type;
    char pad44;
    unsigned char state;
    unsigned char visible;
    char pad47;
    void *animator;
    char pad4C[8];
    Config *config;
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

extern float D_001EF29C;
extern float D_0020D840;
extern DamageTable D_00219E00;
extern int D_0021A7F0;
extern float D_00228DF0[];
extern float D_00228DF8[];
extern float D_00228E08[];
extern float D_00228E14[];
extern MoveTuning D_00228E38;
extern float D_00228E68[];
extern Gait D_00228E78;

extern float func_013708(Moby *moby, float *turnX, float *turnZ, float *tuning);
extern float func_013768(Moby *moby, float *turnX, float *turnZ, Vec4 *target, float *tuning);
extern void func_013878(Moby *moby, float *turnX, float *turnZ, Vec4 *direction, float *tuning);
extern int func_014058(Vec4 *position, int a, int b, float radius);
extern int func_0145D0(Vec4 *position, Vec3 *delta, void *checker, void *arg, float radius);
extern void func_01A2A0(Vec4 *eye);
extern int func_01A4B0(int count, int kind, const Vec4 *position, Vec4 *front, Moby *moby, float damage, float height);
extern int func_028290(void);
extern int func_02FE68(float blend, Path *path, Moby *moby, MoveTuning *tuning, unsigned int flags);
extern int func_02FFC0(Path *path, Moby *moby, MoveTuning *tuning, Gait gait, unsigned int flags);
extern int func_030B38(Path *path, Moby *moby, MoveTuning *tuning, Gait gait, int flags);
extern int func_030CF8(float facing, Path *path, Moby *moby, MoveTuning *tuning, int animation);
extern int func_031268(Path *path, Moby *moby, float *tuning, Route *route, unsigned char *point, Gait gait, int flags);
extern void func_031320(Path *path, Moby *moby, Route *route, unsigned char *point);
extern void func_07C670(Moby *moby, int notify);
extern float func_07CA90(Moby *moby);
extern int func_07CAB8(Moby *moby, int mode);
extern void func_07CB58(Moby *moby, float blend, unsigned int animation);
extern void func_07CD28(Moby *moby, unsigned int animation, int a, int b, float blend, float start);
extern int func_084708(void *volume, Vec4 *point);
extern int func_111600(Vec3 *point, float *depth);
extern void func_1BDAB0(Moby *moby);
extern void func_1BDD40(Moby *moby, int state);
extern void func_1BE698(Moby *moby);
extern int func_1BEA80(Moby *moby);
extern int func_1BEB30(Moby *moby);
extern int func_1BEBA8(Moby *moby);
extern void func_1BECA8(Moby *moby);
extern void func_1BF1C0(Moby *moby, Vec3 *target);

static __inline__ int *Min(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void Step(float *position, float *velocity, float target, float stiffness, float damping, float limit, int steps)
{
    float force;

    if (steps > 0) {
        do {
            force = (target - *position) * stiffness - *velocity * damping;
            *velocity = force;
            if (limit < force) {
                *velocity = limit;
            } else if (force < -limit) {
                *velocity = -limit;
            }
            steps--;
            *position = *position + *velocity;
        } while (steps != 0);
    }
}

static __inline__ void Flat(Vec2 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float SquareLength(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float SquareDistance(const Vec4 *a, const Vec4 *b)
{
    Vec4 delta;

    Sub(&delta, a, b);
    return SquareLength(&delta);
}

static __inline__ Slot *GetSlot(Spawner *spawner, int index)
{
    return &spawner->slots[index];
}

static __inline__ void Moved(Moby *moby)
{
    void (*moved)(Moby *) = moby->type->methods->moved;

    if (moved)
        moved(moby);
}

static __inline__ void Copy(Vec3 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float FlatDistance(const Vec2 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ float GroundDistance(const Vec2 *a, const Vec2 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ void SetPoint(Vec2 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static __inline__ void FlatDelta(Vec3 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static __inline__ void FlatScale(Vec3 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static __inline__ int IsValid(const Handle *handle)
{
    return handle->index != 0xFFFF;
}

static __inline__ void ShootAbove(Moby *moby, const Vec4 *position, float height)
{
    Vec3 target;

    Copy(&target, position);
    target.y += height;
    func_1BF1C0(moby, &target);
}

static __inline__ void SetGround(Vec4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static __inline__ float TurnTo(Moby *moby, Config *config, Vec2 *turn, Vec4 direction)
{
    SetGround(&direction, turn->x, turn->z);
    func_013878(moby, &config->path.turnX, &config->path.turnZ, &direction, D_00228E14);
    return direction.x * moby->front.x + direction.z * moby->front.z;
}

void func_1BCA28(Moby *moby, float dt)
{
    Data *data = moby->data;
    Config *config = moby->config;
    Vec4 eye;

    if (data->delay)
        data->delay--;
    func_01A2A0(&eye);
    switch (moby->state) {
    case 0:
        func_1BDD40(moby, 10);
        func_1BECA8(moby);
        break;
    case 1:
        if (config->route == 0) {
            func_07C670(moby, 1);
            return;
        }
        func_031320(&config->path, moby, config->route, &data->point);
        GetSlot(config->spawner, data->slot)->flags |= 4;
        func_014058(&moby->position, 0, 1, 0.1f);
        func_1BECA8(moby);
        func_1BDD40(moby, 8);
        return;
    case 2:
        func_014058(&moby->position, 0, 1, 0.1f);
        func_1BECA8(moby);
        func_1BDD40(moby, 6);
        return;
    case 3:
        config->path.turn = 0;
        config->ground = 1;
        func_1BDD40(moby, 25);
        GetSlot(config->spawner, data->slot)->flags |= 4;
        func_1BECA8(moby);
        break;
    case 4:
        func_07CB58(moby, 0.0f, 17);
        moby->timer = 2.0f;
        func_1BECA8(moby);
        moby->state = 30;
        break;
    case 6:
        return;
    case 7:
        func_013708(moby, &config->path.turnX, &config->path.turnZ, D_00228E14);
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, func_1BEB30(moby));
        return;
    case 8:
        if (func_084708(config->volume, &eye)) {
            moby->flags &= ~0x20;
            func_1BDD40(moby, 9);
        }
        return;
    case 9:
        if (config->link && (config->link->flags & 0xF) != 1)
            config->link = 0;
        {
            Gait gait = D_00228E78;

            if (func_031268(&config->path, moby, D_00228E08, config->route, &data->point, gait, 0x40)) {
                GetSlot(config->spawner, data->slot)->flags &= ~4;
                if (config->targets)
                    func_1BDD40(moby, 28);
                else if (config->link)
                    func_1BDD40(moby, 26);
                else
                    func_1BDD40(moby, func_1BEB30(moby));
            }
        }
        Moved(moby);
        break;
    case 10:
        if (func_1BEA80(moby)) {
            func_1BDD40(moby, 12);
            break;
        }
        moby->timer -= dt;
        if (moby->timer <= 0.0f)
            func_1BDD40(moby, 11);
        break;
    case 11:
        if (func_1BEA80(moby)) {
            func_1BDD40(moby, 12);
            break;
        }
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, 10);
        break;
    case 12:
        func_013708(moby, &config->path.turnX, &config->path.turnZ, D_00228E14);
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, func_1BEB30(moby));
        break;
    case 13: {
        Gait gait = D_00228E78;

        if (func_030B38(&config->path, moby, &D_00228E38, gait, 0)) {
            func_1BDD40(moby, 14);
        } else {
            Moved(moby);
            func_1BDD40(moby, func_1BEB30(moby));
        }
        break;
    }
    case 14:
        if (func_030CF8(0.0f, &config->path, moby, &D_00228E38, 4)) {
            func_1BDD40(moby, 13);
        } else {
            Moved(moby);
            func_1BDD40(moby, func_1BEB30(moby));
        }
        break;
    case 15:
        func_013708(moby, &config->path.turnX, &config->path.turnZ, D_00228E14);
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, 16);
        break;
    case 16:
        func_1BDAB0(moby);
        if (func_1BEBA8(moby) != 15)
            func_1BDD40(moby, 18);
        func_013768(moby, &config->path.turnX, &config->path.turnZ, &data->eye, D_00228E14);
        break;
    case 18:
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, func_1BEBA8(moby));
        break;
    case 17: {
        Path *path = &config->path;
        int result;

        moby->timer -= dt;
        result = func_02FE68(D_0020D840, path, moby, &D_00228E38, 0);
        if (result == 0 || moby->timer <= 0.0f
            || FlatDistance(&path->goal, &moby->position) < 0.2f * 0.2f) {
            func_1BDD40(moby, func_1BEBA8(moby));
        } else if (result == 2) {
            Vec2 delta;

            Flat(&delta, &path->goal, &moby->position);
            if (delta.x * moby->front.x + delta.z * moby->front.z > 0.99f)
                func_1BDD40(moby, func_1BEBA8(moby));
        } else {
            Moved(moby);
        }
        break;
    }
    case 19: {
        float time = func_07CA90(moby);

        if (time >= 0.4f && time <= 1.3333334f) {
            if (SquareDistance(&eye, &moby->position) <= 2.25f) {
                float damage = D_00219E00.values[D_0021A7F0 - 1][func_028290()][0];

                func_01A4B0(2, 1, &moby->position, &moby->front, moby, damage, 0.0f);
                moby->visible = 1;
            }
        }
        if (func_07CAB8(moby, 0)) {
            if (moby->visible)
                func_1BDD40(moby, 17);
            else
                func_1BDD40(moby, 31);
        }
        Moved(moby);
        func_013708(moby, &config->path.turnX, &config->path.turnZ, D_00228E14);
        break;
    }
    case 20:
        func_013708(moby, &config->path.turnX, &config->path.turnZ, D_00228E14);
        moby->timer -= dt;
        if (moby->timer <= 0.0f)
            func_1BDD40(moby, 16);
        break;
    case 21:
        func_013878(moby, &config->path.turnX, &config->path.turnZ, &data->look, D_00228E68);
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, data->lookState);
        break;
    case 22:
        func_013878(moby, &config->path.turnX, &config->path.turnZ, &data->look, D_00228E68);
        return;
    case 23:
        moby->timer -= dt;
        if (moby->timer <= 0.0f) {
            config->range *= 0.6666667f;
            func_1BDD40(moby, 24);
        }
        break;
    case 24: {
        Path *path = &config->path;

        SetPoint(&path->goal, data->anchor.x, data->anchor.z);
        if (func_02FE68(D_0020D840, path, moby, &D_00228E38, 0) == 0
            || GroundDistance(&data->anchor, &path->goal) <= 0.09f) {
            if (TurnTo(moby, config, &data->anchorTurn, (Vec4){ 0.0f, 0.0f, 0.0f, 1.0f }) >= 0.999f) {
                func_1BDD40(moby, data->arrivalState);
                break;
            }
        }
        Moved(moby);
        break;
    }
    case 25: {
        Gait gait = D_00228E78;
        int result = func_02FFC0(&config->path, moby, &D_00228E38, gait, 3);

        if (config->falls && moby->position.y < -5.0f) {
            moby->position.y = -5.0f;
            config->ground = 3;
            func_07CD28(moby, 20, 0, 1, 0.125f, 0.0f);
        }
        if (result == 0) {
            GetSlot(config->spawner, data->slot)->flags &= ~4;
            if (func_1BEA80(moby))
                func_1BDD40(moby, func_1BEB30(moby));
            else
                func_1BDD40(moby, 10);
        }
        Moved(moby);
        break;
    }
    case 26:
        if (config->link->flags & 0xE) {
            func_1BDD40(moby, 18);
            break;
        }
        func_013768(moby, &config->path.turnX, &config->path.turnZ, &config->link->position, D_00228E14);
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, 27);
        break;
    case 27: {
        float time;

        if (config->link->flags & 0xE) {
            func_1BDD40(moby, 18);
            break;
        }
        time = func_07CA90(moby);
        if (time >= 0.53333336f) {
            func_1BDD40(moby, 18);
            break;
        }
        func_013768(moby, &config->path.turnX, &config->path.turnZ, &config->link->position, D_00228E14);
        if (time >= D_00228DF0[config->step]) {
            ShootAbove(moby, &config->link->position, 0.4f);
            config->step++;
        }
        break;
    }
    case 28:
        if (func_1BEA80(moby)) {
            func_1BDD40(moby, 12);
            break;
        }
        func_013768(moby, &config->path.turnX, &config->path.turnZ, &config->targets->points[data->point], D_00228DF8);
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, 29);
        break;
    case 29:
        if (func_1BEA80(moby)) {
            func_1BDD40(moby, 12);
            break;
        }
        if (func_07CAB8(moby, 0)) {
            func_1BDD40(moby, 30);
            break;
        }
        if (config->step < 2) {
            Route *targets = config->targets;

            func_013768(moby, &config->path.turnX, &config->path.turnZ, &targets->points[data->point], D_00228DF8);
            if (func_07CA90(moby) >= D_00228DF0[config->step]) {
                func_1BF1C0(moby, (Vec3 *)&targets->points[data->point]);
                data->point = (data->point + 1) % targets->count;
                config->step++;
            }
        }
        break;
    case 30:
        if (func_1BEA80(moby)) {
            func_1BDD40(moby, 12);
            break;
        }
        func_013768(moby, &config->path.turnX, &config->path.turnZ, &config->targets->points[data->point], D_00228E14);
        moby->timer -= dt;
        if (moby->timer <= 0.0f)
            func_1BDD40(moby, 29);
        break;
    case 31:
        if (func_07CAB8(moby, 0))
            func_1BDD40(moby, 32);
        break;
    case 32: {
        Path *path = &config->path;
        Vec3 delta;
        int steps, most;
        int hit;

        if (func_1BEBA8(moby) != 15)
            func_1BDD40(moby, 18);
        func_1BDAB0(moby);
        FlatDelta(&delta, &path->goal, &moby->position);
        FlatScale(&delta, path->speed);
        func_013708(moby, &config->path.turnX, &config->path.turnZ, D_00228E14);
        most = 2;
        steps = (int)(D_001EF29C * 59.998802f);
        Step(&path->speed, &path->acceleration, D_00228E38.speed, D_00228E38.move.stiffness, D_00228E38.move.damping, D_00228E38.move.limit, *Min(&steps, &most));
        hit = func_0145D0(&moby->position, &delta, path->checker, 0, 0.2f);
        moby->timer += path->speed;
        if (moby->timer >= 3.0f || hit)
            func_1BDD40(moby, 16);
        Moved(moby);
        break;
    }
    }
    if (IsValid(&data->handle))
        Moved(moby);
    if (config->ground == 3) {
        Vec3 point;
        float depth;

        Copy(&point, &moby->position);
        point.y += 0.2f;
        if (func_111600(&point, &depth) != -1 && depth < 0.2f) {
            config->ground = 0;
            moby->position.y = point.y - depth;
        }
    } else if (config->falls) {
        if (moby->position.y < -5.0f) {
            config->ground = 3;
            moby->position.y = -5.0f;
        }
    }
    func_1BE698(moby);
}
