/* RAC5 role
 * Symbol: func_044088
 * Name: UpdateCrankState
 * Kind: inferred
 * Subsystem: Player / Object interaction
 * Confidence: medium
 * Behavior: Per-frame update of the player state that turns an object held
 *   at arm's length, such as a crank. State 1 moves the player to the fixed
 *   distance from the object while the approach animation runs, state 2 waits
 *   until the stick is pushed, and state 4 turns the player heading by a fixed
 *   angle per frame, keeps the player at that distance and gives the object
 *   the axes of the player. When the turning time passes its limit, state 5
 *   finishes the object by its type and sets the progress to one. In the other
 *   states the progress is the turning time divided by the limit.
 * Evidence: func_0DBC08 builds a rotation around the up vector D_0012DDC8
 *   from D_001049AC degrees, func_0DCBC0 applies it to the heading,
 *   func_043DE0 rearms the turn timer from the stick, and D_001049B0 is the
 *   distance kept from the object. func_0F7948 or func_0F7940 is called by the
 *   type number of the object. That the object is a crank is inferred from the
 *   motion.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x044088; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x044088 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int type_id;
} MobyClass;

typedef struct Player Player;

typedef struct {
    Vec3 side;
    int pad0C;
    Vec3 up;
    int pad1C;
    Vec3 forward;
    int pad2C;
    Vec3 position;
    int pad3C;
    MobyClass *class_data;
    char pad44[0x14];
    Player **user;
} Moby;

typedef struct {
    float value;
    float target;
    float rate;
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    char pad00[0x18];
    unsigned int buttons;
} Input;

struct Player {
    char pad000[0x30];
    Vec3 position;
    char pad03C[0x84];
    Input input;
    char pad0DC[0x26];
    unsigned short pose;
    char pad104[4];
    unsigned short state;
    char pad10A[0xF6];
    Vec3 heading;
    int pad20C;
    Vec3 target;
    char pad21C[0x14];
    float turn_stiffness;
    char pad234[8];
    Spring speed;
    char pad254[0x18];
    float stick;
    char pad270[0xFC];
    int animation;
    char pad370[0x1CC];
    int next_state;
    Moby *crank;
    char pad544[0x0C];
    int turn_timer;
    Vec3 start;
    int pad560;
    float time;
    float progress;
    char pad56C[0x30];
    void *animator;
};

extern float D_000FD40C;
extern float D_001049AC;
extern float D_001049B0;
extern float D_001049B4;
extern float D_001049B8;
extern Moby D_0012DD00;
extern Vec3 D_0012DDC8;

extern float sqrtf(float x);
extern void func_0326B0(Player *player, float a, float b, float c);
extern int func_0438E0(Player *player);
extern float func_05EAB0(void *animator, int animation);
extern float func_05EB30(void *animator);
extern float func_03E540(Player *player);
extern int func_05EB58(void *animator, int flag);
extern int func_044050(Player *player, unsigned int buttons);
extern float func_043DE0(Player *player);
extern void func_0DBC08(float *m, float x, float y, float z, float angle);
extern void func_0DCBC0(Vec3 *out, Matrix *m, Vec3 *v);
extern void func_032060(Player *player);
extern Moby *func_000D90(void);
extern void func_0F7948(Moby *moby);
extern void func_0F7940(Moby *moby, int flag);

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void ScaleTo(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void NormalizeTo(Vec3 *out, const Vec3 *v)
{
    float square = LengthSquared(v);

    if (square < 2.3841858e-07f)
        return;
    ScaleTo(out, v, 1.0f / sqrtf(square));
}

static inline void NormalizeSafe(Vec3 *v)
{
    float square = LengthSquared(v);
    float k;

    if (square < 2.3841858e-07f)
        return;
    k = 1.0f / sqrtf(square);
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void SetLength(Vec3 *out, const Vec3 *v, float length)
{
    ScaleTo(out, v, length / sqrtf(LengthSquared(v)));
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void StepSpring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_000FD40C * 59.998802f);
    int most = 2;
    int count = *Min(&steps, &most);
    int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void WalkToCrank(Player *player)
{
    Vec3 toward;
    Vec3 heading;
    Vec3 offset;
    Vec3 stand;
    float duration, time, part;

    Subtract(&toward, &player->crank->position, &player->position);
    Cross(&heading, &toward, &D_0012DDC8);
    NormalizeTo(&player->target, &heading);
    SetLength(&offset, &toward, D_001049B0);
    Subtract(&stand, &player->crank->position, &offset);
    duration = func_05EAB0(player->animator, player->animation);
    time = func_05EB30(player->animator);
    part = time / duration;
    if (part > 1.0f)
        part = 1.0f;
    player->position.x = (stand.x - player->start.x) * part + player->start.x;
    player->position.y = (stand.y - player->start.y) * part + player->start.y;
    player->position.z = (stand.z - player->start.z) * part + player->start.z;
    player->turn_stiffness = 0.15f;
    player->speed.target = 0.10000001f;
    player->stick = 1.0f;
    func_03E540(player);
    StepSpring(&player->speed.value, &player->speed.rate, player->speed.target, player->speed.stiffness, player->speed.damping, player->speed.limit);
    if (func_05EB58(player->animator, 0))
        player->next_state = 2;
}

void func_044088(Player *player)
{
    Input *input = &player->input;

    func_0326B0(player, 0.1f, 0.2f, 10000.0f);
    if (player->crank == 0 && !func_0438E0(player))
        return;

    switch (player->state) {
    case 1:
        WalkToCrank(player);
        break;
    case 2:
        if (!func_044050(player, input->buttons)) {
            func_043DE0(player);
            if (player->turn_timer != 0)
                player->next_state = 4;
        }
        break;
    case 3:
        break;
    case 4:
        if (!func_044050(player, input->buttons)) {
            Matrix turn;
            Vec3 side;
            Vec3 offset;

            func_0DBC08(turn.m, D_0012DDC8.x, D_0012DDC8.y, D_0012DDC8.z, D_001049AC * 3.1415927f / 180.0f);
            player->time += 0.033333335f;
            func_0DCBC0(&player->target, &turn, &player->heading);
            player->stick = 1.0f;
            player->speed.target = 0.10000001f;
            func_03E540(player);
            StepSpring(&player->speed.value, &player->speed.rate, player->speed.target, player->speed.stiffness, player->speed.damping, player->speed.limit);
            Cross(&side, &D_0012DDC8, &player->heading);
            NormalizeSafe(&side);
            ScaleTo(&offset, &side, D_001049B0);
            Subtract(&player->position, &player->crank->position, &offset);
            Copy(&player->crank->forward, &player->heading);
            Copy(&player->crank->up, &D_0012DDC8);
            Copy(&player->crank->side, &side);
            func_043DE0(player);
            if (player->turn_timer == 0) {
                player->next_state = 2;
            } else if (player->time > D_001049B4) {
                player->next_state = 5;
                player->progress = 1.0f;
                return;
            } else if (player->time > D_001049B8) {
                Moby *camera;

                func_032060(player);
                camera = func_000D90() ? func_000D90() : &D_0012DD00;
                if (Dot(&player->heading, &camera->forward) < 0.0f)
                    player->time -= 0.033333335f;
            }
        }
        break;
    case 5: {
        Moby *crank;
        unsigned int type_id;

        player->pose = 0;
        crank = player->crank;
        type_id = crank->class_data->type_id;
        if (type_id == 0xF7886906)
            func_0F7948(crank);
        else if (type_id == 0x8EFF9FA6)
            func_0F7940(crank, 0);
        player->progress = 1.0f;
        return;
    }
    }
    player->progress = player->time / D_001049B4;
    if (player->crank && *player->crank->user && *player->crank->user != player)
        player->pose = 20;
}
