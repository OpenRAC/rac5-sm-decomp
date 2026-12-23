/* RAC5 role
 * Symbol: func_14E158
 * Name: AttachTetherToTarget
 * Kind: descriptive
 * Subsystem: Multiplayer / Tether
 * Confidence: medium
 * Behavior: Attaches a tether to a target: takes over the target's team,
 *   drops the player who held the tether and announces it to both players, and
 *   places the end of the tether on the target's box, at 0.3 above the
 *   target's origin. The object enters state 2 with its timer at 0.
 * Evidence: func_16A760 and func_16A7D0 work on the target, func_037A20 and
 *   func_116C78 on the dropped player. The two messages use the names stored
 *   at D_001C6C80 (blue) and D_001C6C98 (red), and func_0FCD00 gives the
 *   closest point on the box. The exact game object is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14E158; one complete USA placement
 */

/* LEVEL_17.REL:0x14E158 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int kind;
    Vec3 center;
    float radius;
    Vec3 half_size;
} Shape;

typedef struct {
    int count;
    Shape *shape;
} Collision;

typedef struct {
    char pad_00[0xC];
    Collision *collision;
    char pad_10[0x24];
} Entry;

typedef struct {
    int count;
    Entry *entries;
} Model;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char entry;
    unsigned char state;
    char pad_46[0x12];
    struct Tether *tether;
} Moby;

typedef struct {
    char pad_00[0xFC];
    int team;
} Player;

typedef struct Tether {
    Player *player;
    Moby *target;
    Vec3 start;
    char pad_14[0xC];
    Vec3 end;
    char pad_2C[0xC];
    int timer;
    int team;
} Tether;

extern char D_001C6C80[];
extern char D_001C6C98[];

extern void func_16A760(Moby *target, Moby *user);
extern int func_16A7D0(Moby *target);
extern void func_037A20(Player *player);
extern void func_116C78(Player *player);
extern void func_0A7488(int index, char *sound, int text);
extern void func_103B00(Vec3 *out, const Moby *matrix, const Vec3 *v);
extern float func_0FCD00(Vec3 *closest, const Vec3 *center, const Vec3 *half_size, const Vec4 *right,
                         const Vec4 *up, const Vec4 *forward, const Vec3 *point);

#define ANNOUNCE(index, sound, text) do { func_0A7488(index, sound, text); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ Shape *GetShape(const Moby *moby)
{
    return moby->model->entries[moby->entry].collision->shape;
}

void func_14E158(Moby *moby, Moby *target)
{
    Tether *tether = moby->tether;
    Player *player = tether->player;
    Shape *shape;
    Vec3 center;
    int i;

    func_16A760(target, moby);
    tether->team = func_16A7D0(target);
    if (player != 0) {
        func_037A20(player);
        func_116C78(player);
        tether->player = 0;
        for (i = 0; i < 2; i++) {
            if (player->team != 0)
                ANNOUNCE(i, D_001C6C80, 0x687);
            else
                ANNOUNCE(i, D_001C6C98, 0x686);
        }
    }
    shape = GetShape(target);
    func_103B00(&center, target, &shape->center);
    Copy(&tether->start, (Vec3 *)&moby->position);
    func_0FCD00(&tether->end, &center, &shape->half_size, &target->right, &target->up, &target->forward,
                (Vec3 *)&moby->position);
    tether->end.y = target->position.y + 0.3f;
    moby->state = 2;
    tether->target = target;
    tether->timer = 0;
}
