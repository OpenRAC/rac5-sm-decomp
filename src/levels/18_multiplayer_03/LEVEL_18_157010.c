/* RAC5 role
 * Symbol: func_157010
 * Name: LevelMP03Controller::update
 * Kind: descriptive
 * Subsystem: Multiplayer / Level controller
 * Confidence: high
 * Behavior: Per-frame update of the controller of multiplayer level 3 for
 *   one local player. It keeps up to three objective markers on the nodes, the
 *   turrets, the enemy flag or the own base, depending on the attack state,
 *   and changes the state as nodes are taken, the base opens and the flag is
 *   carried. It also reports which base is weaker, announces a lost lead, a
 *   base in danger and other hints once, and plays a warning sound at random
 *   intervals of 18 to 28 seconds.
 * Evidence: The class callback table names it LevelMP03Controller::update.
 *   func_157FF8 gives the team of a node and func_158008 whether it is active,
 *   func_159BD8 and func_159C10 test a base, func_159CE0 and func_159F38 give
 *   its strength values; func_0A1178 shows a message to one player and
 *   func_0A6F20 plays an announcement. The exact wording of the messages at
 *   D_001D5C78 and later was not read.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x157010; one complete USA placement
 */

/* LEVEL_18.REL:0x157010 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad_00[0x24];
    unsigned int hash;
    char pad_28[0x1C];
} Item;

typedef struct {
    char pad_00[0x34];
    Item *items;
    unsigned int count;
} Table;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0xB8];
    int number;
    char pad_F8[4];
    unsigned char team;
    char pad_FD[3];
    short state;
} Player;

typedef struct {
    Object *flags[2];
    Object *nodes[3];
    Object *bases[2];
    Object *first_turrets[3];
    Object *second_turrets[3];
    int player;
} Level;

typedef struct {
    Object *markers[3];
    float siren;
    void *voice;
    char pad_14[4];
    unsigned char first_warned;
    unsigned char second_warned;
} Controller;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Level *level;
    void *data;
    char pad_5C[0x14];
    float time;
};

typedef struct {
    Player *user;
} TurretData;

typedef struct {
    char pad_00[0x14];
    float values[4];
} Sound;

typedef struct {
    float x;
    float y;
} Vec2;

extern Table *D_001B5D20;
extern Vec2 D_001BF0E8;
extern Vec2 D_001BF0F0;
extern Vec2 D_001BF0F8;
extern Vec2 D_001BF100;
extern int D_001BF108;
extern Sound *D_001BF10C;
extern Sound *D_001BF110;
extern unsigned int D_001BF114;
extern char D_001D5C78[];
extern char D_001D5C90[];
extern char D_001D5CA8[];
extern char D_001D5CC0[];
extern char D_001D5CD0[];
extern char D_001D5CE0[];
extern char D_001D5CF8[];
extern char D_001D5D10[];
extern char D_001D5D28[];
extern char D_001D5D40[];

extern int rand(void);
extern Object *func_06EEF8(Item *item, unsigned int hash, Object *owner, int alpha);
extern void func_06F008(Object *object, int mode);
extern void func_06F0E8(Object *object);
extern void func_072BC8(Object *owner, Sound *sound, void **handle, int loop, int a, int b, unsigned char priority, int c, float volume, float pitch, float range_low, float range_high);
extern int func_0A0F10(int player, int message);
extern int func_0A1178(int player, char *text, int message, unsigned int time);
extern void func_0A6F20(int player, char *name, int id);
extern Player *func_111AA0(int player);
extern unsigned int func_1141D0(void);
extern void func_1141E0(int a, int b, int c, int d);
extern void func_114308(int team);
extern void func_114398(int team);
extern int func_157B58(Object *object, int team);
extern unsigned char func_157FF8(Object *node);
extern int func_158008(Object *node);
extern int func_159BD8(Object *base);
extern int func_159C10(Object *base);
extern float func_159CE0(Object *base);
extern int func_159F28(Object *base);
extern unsigned char func_159F38(Object *base);
extern int func_15A048(Object *base, Player *player);
extern void func_167628(Object *marker, Vec3 *position, Vec2 *range, int icon, int players);

#define SAY(player, text, message)                                              \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 8 bytes shorter */ \
        func_0A1178((player)->number - 1, text, message, 0xFFFFFFFF);           \
    } while (0)

#define ANNOUNCE(slot, text, message)                                           \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 8 of 722 words differ */ \
        func_0A6F20(slot, text, message);                                       \
    } while (0)

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline float DistanceSquared(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void PlaySound(Object *object, Sound *sound, void **handle)
{
    if (sound)
        func_072BC8(object, sound, handle, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

static inline Item *Find(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001B5D20->count; i++) {
        if (D_001B5D20->items[i].hash == hash)
            return &D_001B5D20->items[i];
    }
    return 0;
}

static inline Object *Create(unsigned int hash, Object *owner)
{
    Item *item = Find(hash);

    if (item == 0)
        return 0;
    return func_06EEF8(item, hash, owner, 0xFF);
}

static inline void RemoveMarker(Controller *control, unsigned int index)
{
    if (control->markers[index]) {
        func_06F008(control->markers[index], 1);
        func_06F0E8(control->markers[index]);
        control->markers[index] = 0;
    }
}

void func_157010(Object *object, float step)
{
    Level *level = object->level;
    Controller *control = (Controller *)object->data;
    Player *player = func_111AA0(level->player);
    int team = player->team;
    Object *base;
    int i;

    if (team == 0)
        base = level->bases[0];
    else
        base = level->bases[1];
    object->time += step;
    control->siren -= step;
    if (object->state == 0) {
        if (control->voice == 0)
            PlaySound(object, D_001BF10C, &control->voice);
        if (++D_001BF114 >= 4)
            object->state = 1;
    } else if (object->state == 1) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            Object *node = level->nodes[i];

            if (func_158008(node) == 0 || func_157FF8(node) != team) {
                if (control->markers[i] == 0)
                    control->markers[i] = Create(0x0EC2F48F, node);
            } else {
                RemoveMarker(control, i);
            }
            if (control->markers[i])
                func_167628(control->markers[i], &node->position, &D_001BF0E8, 0x51, 1 << level->player);
        }
        if (func_159BD8(base) || func_157B58(object, team)) {
            SAY(player, D_001D5C78, -0x9C);
            object->state = 2;
        }
    } else if (object->state == 2) {
        Object **turrets = team == 0 ? level->first_turrets : level->second_turrets;
        unsigned int i;

        for (i = 0; i < 3; i++) {
            Object *turret = turrets[i];

            if (turret->state == 0) {
                if (control->markers[i] == 0)
                    control->markers[i] = Create(0x0EC2F48F, turret);
            } else {
                RemoveMarker(control, i);
            }
            if (control->markers[i]) {
                Vec3 position;

                Copy(&position, &turret->position);
                position.y += -0.35f;
                func_167628(control->markers[i], &position, &D_001BF0F0, 0x4C, 1 << level->player);
            }
        }
        if (func_15A048(base, player)) {
            SAY(player, D_001D5C90, -0x9A);
            object->state = 3;
        } else if (func_159BD8(base) == 0 && func_157B58(object, team) == 0) {
            object->state = 1;
        }
    } else if (object->state == 3) {
        Object *flag = team == 0 ? level->flags[0] : level->flags[1];

        if (control->markers[0] == 0)
            control->markers[0] = Create(0x0EC2F48F, flag);
        if (control->markers[0])
            func_167628(control->markers[0], &flag->position, &D_001BF100, 0x53, 1 << level->player);
        if (player->state == 0x4A) {
            object->state = 4;
            SAY(player, D_001D5CA8, -0x9B);
        } else if (func_15A048(base, player) == 0) {
            object->state = 2;
        }
    } else if (object->state == 4) {
        Object *goal = team == 0 ? level->bases[1] : level->bases[0];

        if (control->markers[0] == 0)
            control->markers[0] = Create(0x0EC2F48F, goal);
        if (control->markers[0]) {
            Vec3 position;

            Copy(&position, &goal->position);
            position.y += 10.0f;
            func_167628(control->markers[0], &position, &D_001BF0F8, 0x53, 1 << level->player);
        }
        if (player->state != 0x4A)
            object->state = 3;
    }
    if (func_1141D0() == 0) {
        if (func_159F28(level->bases[0])) {
            func_114308(1);
            func_1141E0(1, 0, 0x5A, 0);
        } else if (func_159F28(level->bases[1])) {
            func_114308(0);
            func_1141E0(1, 0, 0x5A, 0);
        }
    }
    {
        unsigned int first = func_159F38(level->bases[0]);
        unsigned int second = func_159F38(level->bases[1]);

        if (D_001BF108 != 0 && second < first) {
            D_001BF108 = 0;
            func_114308(0);
            for (i = 0; i < 2; i++)
                ANNOUNCE(i, D_001D5CC0, 0x66E);
        } else if (D_001BF108 != 1 && first < second) {
            D_001BF108 = 1;
            func_114308(1);
            for (i = 0; i < 2; i++)
                ANNOUNCE(i, D_001D5CD0, 0x66F);
        }
    }
    {
        int owner = func_157FF8(level->nodes[0]);

        if (func_157FF8(level->nodes[1]) == owner && func_157FF8(level->nodes[2]) == owner) {
            if ((owner == 0 && func_159CE0(level->bases[0]) > func_159CE0(level->bases[1]))
                || (owner == 1 && func_159CE0(level->bases[1]) > func_159CE0(level->bases[0])))
                func_114398(owner);
        }
    }
    if (object->time > 10.0f)
        SAY(player, D_001D5CE0, -0x91);
    if (func_0A0F10(player->number - 1, -0x92) == 0) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            if (DistanceSquared(&player->position, &level->nodes[i]->position) < 100.0f) {
                SAY(player, D_001D5CF8, -0x92);
                break;
            }
        }
    }
    if (func_0A0F10(player->number - 1, -0x9D) == 0) {
        Object **turrets = team == 0 ? level->first_turrets : level->second_turrets;
        unsigned int i;

        for (i = 0; i < 3; i++) {
            if (((TurretData *)turrets[i]->data)->user == player) {
                SAY(player, D_001D5D10, -0x9D);
                break;
            }
        }
    }
    if (control->second_warned == 0 && func_159C10(level->bases[1]) && func_159BD8(level->bases[1])) {
        for (i = 0; i < 2; i++)
            ANNOUNCE(i, D_001D5D28, 0x692);
        control->second_warned = 1;
    }
    if (control->first_warned == 0 && func_159C10(level->bases[0]) && func_159BD8(level->bases[0])) {
        for (i = 0; i < 2; i++)
            ANNOUNCE(i, D_001D5D40, 0x691);
        control->first_warned = 1;
    }
    if (control->siren < 0.0f && D_001BF110) {
        PlaySound(object, D_001BF110, 0);
        control->siren = RandomRange(18.0f, 28.0f);
    }
}
