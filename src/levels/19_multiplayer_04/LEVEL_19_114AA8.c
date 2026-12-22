/* RAC5 role
 * Symbol: func_114AA8
 * Name: RespawnPlayerAt
 * Kind: descriptive
 * Subsystem: Multiplayer / Respawn
 * Confidence: medium
 * Behavior: Restarts a multiplayer player at a given transform. It resets
 *   the player state, weapon and controls, copies the transform into the
 *   player and its actor, registers the actor bounds in one of two collision
 *   grids or removes them, resets the facing and ground values, clears a
 *   hidden bit on two actors and marks the player's slot in the four-entry
 *   table.
 * Evidence: func_046CB8 selects the weapon, func_0749E8 computes the actor
 *   bounds and func_086608 inserts the node into the collision grid.
 *   D_002DF788 is the four-slot player table, and func_1170B8 sets up the
 *   camera of the player number. The meaning of the state bit cleared at 0x960
 *   is not proven.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x114AA8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x114AA8 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct ModelEntry {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor {
    Matrix m;
    Model *model;
    unsigned char model_index;
    char pad45[0x1F];
    int flags;
    char pad68[0xC];
    unsigned short tint;
} Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct Player {
    Matrix m;
    char pad040[0xB4];
    int number;
    int index;
    char pad0FC[4];
    short item;
    short item_time;
    char pad104[8];
    unsigned short tint;
    char pad10E[0xF2];
    Vec4 facing;
    Vec4 aim;
    char pad220[0xBC];
    float ground;
    float last_ground;
    char pad2E4[0x88];
    int field_36C;
    char pad370[0x22C];
    Actor *actor;
    char pad5A0[4];
    Actor *shadow;
    char pad5A8[0x3B8];
    unsigned long state_bits;
    char pad968[0x660];
    int weapon;
    char padFCC[4];
    Proxy proxy;
} Player;

typedef struct Pool {
    char pad00[0x68];
} Pool;

typedef struct Slot {
    Player *player;
    char pad04[0x19];
    unsigned char respawned;
    char pad1E[2];
} Slot;

extern int D_001D16A0;
extern Pool D_001DE578[];
extern Slot D_002DF788[];

extern void func_033808(Player *player);
extern void func_035A50(Player *player);
extern void func_022960(int mode, int index);
extern void func_113630(Player *player);
extern void func_06FC38(Actor *actor, float time, unsigned int index);
extern int func_046CB8(Player *player, int weapon, int force);
extern void func_05CF08(Player *player, unsigned int mode);
extern void func_05CF80(Player *player, int first, int second, int third);
extern int func_0749E8(void *min, void *max, void *owner);
extern void func_086608(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern void func_0153E0(void *key);
extern void func_066150(void *key);
extern void func_1170B8(int player);

static inline void CopyVec3(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static inline unsigned int ProxyFlags(Actor *o)
{
    Model *model = o->model;
    ModelEntry *entry = &model->entries[o->model_index];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (entry->option0C == 0)
        fl = alt;
    if (entry->option10 != 0)
        fl |= 0x100;
    if (entry->option14 != 0)
        fl |= 0x200;
    if (model->mode == 1)
        fl |= 0x800;
    if (((unsigned int)o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_086608(&D_001DE578[far], proxy, min, max, flags);
}

static inline void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_0749E8(&min, &max, proxy->owner) != 0) {
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    } else {
        Unlink(proxy);
    }
}

void func_114AA8(Player *player, Matrix *spawn)
{
    unsigned int i;

    func_033808(player);
    func_035A50(player);
    func_022960(D_001D16A0, player->index);
    func_113630(player);
    player->item = -1;
    player->item_time = 0;
    player->field_36C = 0;
    func_06FC38(player->actor, 0.0f, 0);
    func_046CB8(player, player->weapon, 1);
    func_05CF08(player, 0x34);
    func_05CF80(player, 0, 0xFFFF, 0x34);
    CopyMatrix(&player->m, spawn);
    CopyMatrix(&player->actor->m, spawn);
    MoveProxy(&player->proxy, ProxyFlags(player->actor) | 0x40);
    CopyVec3(&player->facing, &spawn->forward);
    CopyVec3(&player->aim, &spawn->forward);
    player->ground = spawn->pos.y;
    player->last_ground = spawn->pos.y;
    player->actor->flags &= ~0x20;
    player->shadow->flags &= ~0x20;
    func_0153E0(player->actor);
    func_066150(player->actor);
    player->state_bits &= ~0x4000000000000UL;
    player->actor->tint = player->tint;
    func_1170B8(player->number - 1);
    for (i = 0; i < 4; i++) {
        if (D_002DF788[i].player == player) {
            D_002DF788[i].respawned = 1;
            break;
        }
    }
}
