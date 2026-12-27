/* RAC5 role
 * Symbol: func_105938
 * Name: UpdateShips
 * Kind: descriptive
 * Subsystem: Space Combat / Ships
 * Confidence: medium
 * Behavior: Runs one frame for every ship of all ship groups. It ages the
 *   ship, takes dead ships out of the list after 26 frames, starts the
 *   explosion of a ship whose health is used up, and otherwise calls the move
 *   handler of its type, builds its world, body and gun matrices, updates its
 *   eight mounts, three engine trails, fades, light and two loop sounds, and
 *   moves the link pointer on. The live count of each group is stored, and
 *   when any ship is left the ribbons of all three trails of every living ship
 *   are written into one buffer.
 * Evidence: D_0016FD68 holds per kind a table of 28-byte type records; the
 *   entries at 0x10 and 0x18 are called with the ship. func_0EC3A0,
 *   func_0ECD00 and func_0EC9F8 multiply, scale and translate matrices,
 *   func_0EAD10 transforms the light position that is appended to the list
 *   D_002F3D20, func_12B2C0 and func_12B488 start and stop positional sounds
 *   13 and 15. That the objects are ships is inferred from the weapon mounts,
 *   engine trails and sounds; the meaning of the health limit 100000 is not
 *   known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x106B68
 */

/* LEVEL_15.REL:0x106B68 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Matrix;

typedef struct Ship Ship;

typedef struct {
    char pad00[0x24];
    Vec3 position;
} Voice;

typedef struct {
    int word_00;
    int word_04;
    int word_08;
    int word_0C;
    void (*move)(Ship *ship);
    int word_14;
    void (*finish)(Ship *ship);
} ShipType;

typedef struct {
    ShipType *types;
    int count;
} ShipClass;

typedef struct {
    int word_00;
    int word_04;
    int word_08;
} MountSetup;

typedef struct {
    int kind;
    float value;
    char pad08[0x60 - 0x08];
    MountSetup mounts[8];
    char padC0[0x154 - 0xC0];
    float life;
} Setup;

typedef struct {
    char pad00[0x30];
} Mount;

typedef struct {
    float value;
    float rate;
} Fade;

typedef struct {
    Vec3 position;
    Vec3 direction;
} Point;

typedef struct {
    char pad00[0x30];
    Point previous;
    Point current;
    float phases[2];
} Trail;

typedef struct {
    float value;
    float speed;
    float target;
} Spring;

struct Ship {
    Ship *next;
    int type;
    unsigned char silent;
    unsigned char dead;
    unsigned char flags;
    char pad0B[0x3C - 0x0B];
    Matrix place;
    Matrix local;
    Matrix world;
    Matrix body;
    Matrix guns;
    char queue[0x260 - 0x12C];
    float scale;
    float age;
    int word_268;
    float health;
    float glow;
    int word_274;
    Mount mounts[8];
    Fade fades[2];
    char pad408[0x430 - 0x408];
    Setup *setup;
    int light;
    void *pose;
    Trail trails[3];
    Spring thrust;
    int emitter;
    Voice *engine[3];
    Voice *extra;
};

typedef struct {
    Ship *first;
    Ship *free;
} ShipList;

typedef struct Group {
    struct Group *next;
    int word_04;
    int word_08;
    ShipList *ships;
    int count;
} Group;

typedef struct {
    int word_00;
    int word_04;
    Group *groups;
} Fleet;

typedef struct {
    Vec3 position;
    float radius;
    int kind;
    int *owner;
} Light;

typedef struct {
    char pad000[0x174];
    Light *items;
    int count;
} LightList;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad00[0x10];
    float range;
} SoundGroup;

typedef struct {
    char pad00[8];
    float pitch;
    float inner;
    float outer;
    char pad14[0x28 - 0x14];
    float volume;
} SoundInfo;

typedef struct {
    char pad000[0xCC];
} MountShape;

typedef struct {
    char pad000[0x250];
} MountGun;

typedef struct {
    char pad00[0x2C];
    float scale;
} Tuning;

typedef struct {
    char pad00[8];
    float width;
    float width_rate;
    char keys[0x30];
} Ribbon;

extern SoundInfo D_0015D5C8[];
extern Ribbon *D_0015C6E0[3];
extern Vec3 D_0016FC58;
extern Vec3 D_0016FC98[3];
extern Vec3 D_0016FD20[1];
extern const float D_0016FD30[1];
extern ShipClass D_0016FD68[];
extern Listener D_00177D78;
extern unsigned char D_002A8B74;
extern float D_002ED18C;
extern MountShape D_002ED2E8[8];
extern Tuning D_002ED97C;
extern char D_002EDA38[];
extern MountGun D_002EE440[8];
extern SoundGroup D_002F2FE0[];
extern LightList D_002F3D20;

extern float fabsf(float x);
extern void func_092B60(int owner, unsigned char flag, float value, float amount);
extern char *func_0D0728(char *out, Trail *trail, char *keys, int count, Vec3 *right, Vec3 *up, Vec3 *forward, Point *end, float width);
extern void func_0EABF0(Vec3 *out, const Matrix *m, const Vec3 *point);
extern void func_0EAD10(Vec3 *out, const Matrix *m, const Vec3 *points, int count);
extern void func_0EC3A0(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_0EC9F8(Matrix *out, void *unused, const Matrix *in, float x, float y, float z);
extern void func_0ECD00(Matrix *out, void *unused, const Matrix *in, float x, float y, float z);
extern void func_0F51F0(Vec3 *position);
extern void func_0F6E90(int index, int emitter, Vec3 *position, float scale);
extern void func_0FCF38(Matrix *out, void *queue);
extern void func_0FF0B0(Mount *mount, MountShape *shape, MountGun *gun, MountSetup *setup, Matrix *world, Matrix *guns, void *pose);
extern void func_1053D8(Ship *ship);
extern void func_105610(Ship *ship);
extern void func_105798(Ship *ship);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *position, Voice **voice, float inner, float outer, float volume, float pitch);
extern void func_12B488(Voice **voice, int sound);
extern void func_13B630(char *emitter);
extern void func_13EB68(Trail *trail, Ribbon *ribbon, float t);
extern char *func_13ECD8(int count);
extern void func_13ECF8(Ribbon *ribbon, int count);

static __inline__ void Transform(Vec3 *out, const Matrix *m, const Vec3 *point)
{
    func_0EABF0(out, m, point);
}

static __inline__ void Add(float *value, float amount)
{
    *value += amount;
}

static __inline__ Matrix *World(Ship *ship)
{
    return &ship->world;
}

static __inline__ Matrix *Local(Ship *ship)
{
    return &ship->local;
}

static __inline__ Setup *GetSetup(Ship *ship)
{
    return ship->setup;
}

static __inline__ Spring *Thrust(Ship *ship)
{
    return &ship->thrust;
}

static __inline__ int *ShipLight(Ship *ship)
{
    return &ship->light;
}

static __inline__ Voice **Engine(Ship *ship)
{
    return &ship->engine[0];
}

static __inline__ Voice **Extra(Ship *ship)
{
    return &ship->extra;
}

static __inline__ float GetScale(Ship *ship)
{
    return ship->scale;
}

static __inline__ float GetHealth(Ship *ship)
{
    return ship->health;
}

static __inline__ float GetAge(Ship *ship)
{
    return ship->age;
}

static __inline__ Mount *GetMount(Ship *ship, int index)
{
    return &ship->mounts[index];
}

static __inline__ Ship *First(const Group *group)
{
    return group->ships->first;
}

static __inline__ unsigned char HasMounts(Ship *ship)
{
    return ship->flags & 1;
}

static __inline__ void Release(ShipList *ships, Ship **link, Ship *ship, Ship *next)
{
    *link = next;
    ship->next = ships->free;
    ships->free = ship;
}

static __inline__ Vec3 *Position(Ship *ship)
{
    return &ship->world.position;
}

static __inline__ unsigned char IsDead(const Ship *ship)
{
    return ship->dead;
}

static __inline__ void Multiply(Matrix *out, const Matrix *a, const Matrix *b)
{
    func_0EC3A0(out, a, b);
}

static __inline__ unsigned char IsSilent(const Ship *ship)
{
    return ship->silent;
}

static __inline__ void Translate(const Vec3 *offset, Matrix *out, const Matrix *in)
{
    func_0EC9F8(out, 0, in, offset->x, offset->y, offset->z);
}

static __inline__ void Scale(Matrix *out, const Matrix *in, float scale)
{
    func_0ECD00(out, 0, in, scale, scale, scale);
}

static __inline__ void ScaleBy(const Tuning *tuning, Matrix *out, const Matrix *in)
{
    Scale(out, in, tuning->scale);
}

static __inline__ void Relax(float *value, float *speed, float target, float decay, float rate)
{
    float offset = *value - target;
    float push = (*speed + offset * rate) * decay;
    float next = push + offset * decay;

    *value = next + target;
    *speed = push - next * rate;
}

static __inline__ float Target(const Spring *spring)
{
    return spring->target;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ float Abs(float x)
{
    return fabsf(x);
}

static __inline__ float Saturate(float x)
{
    x += Abs(x);
    return (x + 2.0f - Abs(2.0f - x)) * 0.25f;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - Abs(b - a)) * 0.5f;
}

static __inline__ ShipType *Type(Ship *ship)
{
    ShipClass *group = &D_0016FD68[GetSetup(ship)->kind];

    return &group->types[ship->type];
}

static __inline__ unsigned char HasVoice(Voice *const *voice)
{
    return *voice != 0;
}

static __inline__ void Dispatch(Ship *ship, void (*handler)(Ship *ship))
{
    if (handler != 0)
        handler(ship);
}

static __inline__ void SetLight(Light *light, const Vec3 *position, float radius, int kind, int *owner)
{
    light->position = *position;
    light->radius = radius;
    light->kind = kind;
    light->owner = owner;
}

static __inline__ unsigned char HasRoom(const LightList *list)
{
    return list->count < 256;
}

static __inline__ void AddLight(LightList *list, const Vec3 *position, float radius, int kind, int *owner)
{
    if (HasRoom(list)) {
        SetLight(&list->items[list->count], position, radius, kind, owner);
        list->count++;
    }
}

static __inline__ SoundGroup *Group_(int sound)
{
    return &D_002F2FE0[sound];
}

static __inline__ void MoveVoice(Voice *voice, const Vec3 *position)
{
    voice->position = *position;
}

static __inline__ Vec3 *Position_(Listener *listener)
{
    return &listener->position;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void PlaySound(SoundInfo *table, int sound, SoundGroup *group, Vec3 *position, Voice **voice)
{
    SoundInfo *info = &table[sound];

    func_12B2C0(sound, group, position, voice, info->inner, info->outer, info->volume, info->pitch);
}

static __inline__ void UpdateSound(SoundInfo *table, int sound, Voice **voice, Vec3 *position)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = Group_(sound);
    float distance = DistanceSquared(Position_(listener), position);

    if (*voice != 0) {
        MoveVoice(*voice, position);
        if (group->range <= distance)
            func_12B488(voice, sound);
    } else if (distance < group->range) {
        PlaySound(table, sound, group, position, voice);
    }
}

static __inline__ char *DrawTrail(char *out, Trail *trail, Ribbon *ribbon, Matrix *m, float t)
{
    func_13EB68(trail, ribbon, t);
    return func_0D0728(out, trail, ribbon->keys, 2, &m->right, &m->up, &m->forward, &trail->current, ribbon->width + ribbon->width_rate * t);
}

void func_105938(Fleet *fleet)
{
    Matrix pose;
    Vec3 lights[1];
    int total = 0;
    Group *group;

    for (group = fleet->groups; group != 0; group = group->next) {
        ShipList *ships = group->ships;
        int count = group->count;
        Ship **link = &ships->first;
        Ship *ship;
        Ship *next;

        for (ship = *link; ship != 0; ship = next) {
            Setup *setup;
            float scale;
            int i;
            int k;
            unsigned int j;

            next = ship->next;
            Add(&ship->age, 1.0f);
            if (IsDead(ship)) {
                if (GetAge(ship) > 26.0f) {
                    count--;
                    func_105610(ship);
                    Release(ships, link, ship, next);
                }
                continue;
            }
            if (GetHealth(ship) <= 0.0f) {
                if (IsSilent(ship)) {
                    count--;
                    func_105610(ship);
                    Release(ships, link, ship, next);
                } else {
                    func_0F6E90(3, ship->emitter, Position(ship), GetScale(ship) * D_0016FD30[0]);
                    func_0F51F0(Position(ship));
                    func_105798(ship);
                }
                continue;
            }
            setup = GetSetup(ship);
            if (setup->value < 100000.0f)
                func_092B60(0x189F, 0x4B, setup->value, GetHealth(ship));
            if (setup->life <= GetAge(ship))
                D_002A8B74 = 1;
            Dispatch(ship, Type(ship)->move);
            func_0FCF38(Local(ship), ship->queue);
            Multiply(&pose, Local(ship), &ship->place);
            Scale(World(ship), &pose, GetScale(ship));
            Translate(&D_0016FC58, &ship->body, &ship->world);
            ScaleBy(&D_002ED97C, &ship->guns, &ship->body);
            if (HasMounts(ship)) {
                Setup *mounted = GetSetup(ship);

                for (i = 0; i < 8; i++)
                    func_0FF0B0(GetMount(ship, i), &D_002ED2E8[i], &D_002EE440[i], &mounted->mounts[i], World(ship), &ship->guns, ship->pose);
            }
            Relax(&Thrust(ship)->value, &Thrust(ship)->speed, Target(Thrust(ship)), D_002ED18C, (0.5f * STEP));
            for (j = 0; j < 3; j++) {
                Trail *trail = &ship->trails[j];

                Copy(&trail->previous.position, &trail->current.position);
                Copy(&trail->previous.direction, &trail->current.direction);
                Transform(&trail->current.position, World(ship), &D_0016FC98[j]);
                Negate(&trail->current.direction, &pose.forward);
            }
            for (i = 0; i < 2; i++)
                ship->fades[i].value = Saturate(ship->fades[i].value + ship->fades[i].rate);
            func_1053D8(ship);
            scale = GetScale(ship);
            func_0EAD10(lights, World(ship), D_0016FD20, 1);
            for (k = 0; k < 1; k++)
                AddLight(&D_002F3D20, &lights[k], scale * D_0016FD30[k], 0x1F, ShipLight(ship));
            Dispatch(ship, Type(ship)->finish);
            UpdateSound(D_0015D5C8, 13, Engine(ship), Position(ship));
            if (HasVoice(Extra(ship)))
                UpdateSound(D_0015D5C8, 15, Extra(ship), Position(ship));
            ship->glow = Min(ship->glow + 0.12f, 1.0f);
            link = &ship->next;
        }
        group->count = count;
        total += count;
    }
    func_13B630(D_002EDA38);
    if (total > 0) {
        int ribbons = total * 3;
        char *out = func_13ECD8(ribbons);

        if (out != 0) {
            Group *current;

            for (current = fleet->groups; current != 0; current = current->next) {
                Ship *ship;

                for (ship = First(current); ship != 0; ship = ship->next) {
                    unsigned int i;
                    float thrust;

                    if (IsDead(ship))
                        continue;
                    thrust = Thrust(ship)->value;
                    for (i = 0; i < 3; i++) {
                        out = DrawTrail(out, &ship->trails[i], D_0015C6E0[i], &ship->world, thrust);
                    }
                }
            }
            func_13ECF8(D_0015C6E0[0], ribbons);
        }
    }
}
