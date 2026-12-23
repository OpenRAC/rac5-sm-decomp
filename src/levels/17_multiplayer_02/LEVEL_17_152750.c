/* RAC5 role
 * Symbol: func_152750
 * Name: UpdateLevelMP02Controller
 * Kind: descriptive
 * Subsystem: Multiplayer / Level controller
 * Confidence: high
 * Behavior: Per-frame update of the controller of the second multiplayer
 *   level for one player. It counts the match time down and ends the match
 *   when it runs out. While the player is in a vehicle it places markers over
 *   the hostile bases, and otherwise over the vehicles that can be entered;
 *   unused markers are removed. It passes the number of enemies that aim at
 *   the player and the nearest distance on, shows a hint once, counts the
 *   bases of both kinds, ends the match when one side has none, and announces
 *   a new low or a lead of two bases.
 * Evidence: The class callback table names this function
 *   LevelMP02Controller::update; LEVEL_17:0x153070 fills the object lists
 *   D_001B11FC to D_001B1210, func_112478 returns the player by index,
 *   func_037A10 tells whether his vehicle pointer is set, func_06FE68 creates
 *   marker objects and func_15AFB8 places them. That the lists hold vehicles
 *   and bases is an inference from their use.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x152750; one complete USA placement
 */

/* LEVEL_17.REL:0x152750 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float width, height;
} Vec2;

typedef struct {
    char pad00[0x20];
    unsigned int id;
    char pad24[0x10];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Model;

typedef struct {
    int index;
} Params;

typedef struct Object Object;

typedef struct {
    unsigned char in_vehicle;
    char pad01[3];
    Object *markers[6];
    float timer;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
    float pad3C;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float time;
    char pad74[0xC];
};

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0xB8];
    int slot;
    char padF8[4];
    int team;
    char pad100[0x49C];
    Object *body;
    char pad5A0[0x3C];
    Object *vehicle;
} Player;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

extern Table *D_001A7EA0;
extern Object *D_001B11FC;
extern Object *D_001B1200;
extern Object *D_001B1204;
extern Object *D_001B1208;
extern Object *D_001B120C;
extern Object *D_001B1210;
extern Vec2 D_001B1218;
extern Vec2 D_001B1220;
extern unsigned int D_001B1228;
extern int D_001B122C;
extern float D_001B1230;
extern unsigned char D_001B1234;
extern char D_001C0100[];
extern Vec3 D_001C01C8;
extern char D_001C73C0[];
extern char D_001C73D8[];
extern char D_001C73E8[];

extern int func_037A10(Player *player);
extern Object *func_06FE68(Entry *entry, unsigned int key, char *tag, int flags);
extern void func_06FF78(Object *object, int now);
extern void func_070058(Object *object);
extern int func_0A13F8(int slot, int id);
extern int func_0A1660(int slot, char *text, int id, unsigned int mask);
extern void func_0A4CC0(unsigned char mode, float value);
extern void func_0A7488(int index, char *text, int id);
extern Player *func_112478(int index);
extern int func_1125C8(void);
extern int func_1125D8(void);
extern void func_114B98(int a, int b, int c, int d);
extern void func_114CC0(int winner);
extern void func_114D50(int leader);
extern void func_11C918(int index, unsigned int count, unsigned char range, float square);
extern Object *func_14F910(Object *object);
extern int func_153200(void);
extern void func_15AFB8(Object *marker, const Vec3 *position, const Vec2 *size, int icon, int mask);
extern int func_16A7D0(Object *object);
extern int func_16A7E0(Object *object);
extern int func_16A818(Object *object);

static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ void KeepAbove(float *value, float *low, float limit)
{
    *low = limit;
    *value = *Larger(low, value);
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *base, const Vec3 *v, float scale)
{
    out->x = base->x + v->x * scale;
    out->y = base->y + v->y * scale;
    out->z = base->z + v->z * scale;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001A7EA0->count; i++) {
        if (D_001A7EA0->entries[i].id == id)
            return &D_001A7EA0->entries[i];
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int id, unsigned int key, char *tag, int flags)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_06FE68(entry, key, tag, flags);
}

static __inline__ int HasMarker(Object **markers, unsigned int index)
{
    return markers[index] != 0;
}

static __inline__ void Remove(Object **slot)
{
    if (*slot != 0) {
        func_06FF78(*slot, 1);
        func_070058(*slot);
        *slot = 0;
    }
}

static __inline__ int IsActive(const Object *object)
{
    return object->flags & 1;
}

static __inline__ int IsOpen(const Object *object)
{
    return (object->flags & 1) && object->mode != 3 && object->mode != 1;
}

void func_152750(Object *object, float seconds)
{
    Params *params = object->params;
    State *state = object->state;
    Player *player = func_112478(params->index);
    float low;
    float zero;
    unsigned int ours;
    unsigned int theirs;
    Object *base;

    state->timer -= seconds;
    zero = 0.0f;
    KeepAbove(&state->timer, &low, zero);
    if (func_1125C8()) {
        func_0A4CC0(30, state->timer);
        if (state->timer <= 0.0f) {
            func_114B98(1, 0, 90, 1);
            return;
        }
    }
    if (object->mode == 0) {
        object->mode = 1;
    } else if (object->mode == 1) {
        float nearest;
        unsigned int count;
        Object *seeker;
        int driving;

        object->time += seconds;
        if (state->in_vehicle) {
            int ready = func_153200();
            Object *target;
            unsigned int i = 0;

            for (target = D_001B1204; target != D_001B1208; target++) {
                int hostile = func_16A7D0(target) != player->team;
                int held = func_16A818(target);
                int icon = held ? 0x52 : 0x48;

                if (held ? (!ready && IsActive(target)) : (IsActive(target) && func_16A7E0(target))) {
                    Remove(&state->markers[i]);
                } else if (hostile && IsActive(target) && HasMarker(state->markers, i)) {
                    func_15AFB8(state->markers[i], &target->position, &D_001B1218, icon, 1 << params->index);
                    i++;
                } else if (hostile && IsActive(target) && state->markers[i] == 0) {
                    Object *marker = Spawn(0x0EC2F48F, 0x0EC2F48F, D_001C0100, 0xFF);

                    state->markers[i] = marker;
                    if (marker != 0) {
                        func_15AFB8(marker, &target->position, &D_001B1218, icon, 1 << params->index);
                        i++;
                    }
                } else if (state->markers[i] != 0 && IsActive(target)) {
                    func_06FF78(state->markers[i], 1);
                    func_070058(state->markers[i]);
                    state->markers[i] = 0;
                }
            }
        } else {
            Object *target;
            unsigned int i = 0;

            for (target = D_001B11FC; target != D_001B1200; target++) {
                if (IsOpen(target)) {
                    Vec3 position;

                    if (HasMarker(state->markers, i)) {
                        AddScaled(&position, &target->position, &D_001C01C8, -1.0f);
                        func_15AFB8(state->markers[i], &position, &D_001B1220, 0x4E, 1 << params->index);
                        i++;
                    } else {
                        Object *marker;

                        AddScaled(&position, &target->position, &D_001C01C8, -1.0f);
                        marker = Spawn(0x0EC2F48F, 0x0EC2F48F, D_001C0100, 0xFF);
                        state->markers[i] = marker;
                        if (marker != 0) {
                            func_15AFB8(marker, &position, &D_001B1220, 0x4E, 1 << params->index);
                            i++;
                        }
                    }
                } else {
                    Remove(&state->markers[i]);
                }
            }
        }
        driving = func_037A10(player);
        if (state->in_vehicle != driving) {
            unsigned int i;

            state->in_vehicle = !state->in_vehicle;
            for (i = 0; i < 6; i++)
                Remove(&state->markers[i]);
        }
        nearest = 10000.0f;
        count = 0;
        for (seeker = D_001B120C; seeker != D_001B1210; seeker++) {
            if (IsActive(seeker) && seeker->mode == 2) {
                Object *victim = func_14F910(seeker);

                if (victim == player->body || victim == player->vehicle) {
                    float square = DistanceSquared(&seeker->position, &player->position);

                    if (square < nearest)
                        nearest = square;
                    count++;
                }
            }
        }
        func_11C918(player->slot - 1, count, 30, nearest);
        if (func_0A13F8(player->slot - 1, -0x65) == 0 && D_001B1230 < object->time)
            func_0A1660(player->slot - 1, D_001C73C0, -0x65, 0xFFFFFFFF);
    }
    ours = 0;
    theirs = 0;
    for (base = D_001B1204; base != D_001B1208; base++) {
        if (IsActive(base)) {
            unsigned int id = base->model->parts[base->part].id;

            if (id == 0x6CC61D05 || id == 0x7339BD7A)
                ours++;
            else
                theirs++;
        }
    }
    if (theirs == 0 || D_001B1234) {
        func_114CC0(0);
        func_114B98(1, 0, 90, 0);
        return;
    }
    if (ours == 0 && func_1125D8()) {
        func_114CC0(1);
        func_114B98(1, 0, 90, 0);
        return;
    }
    if (ours < D_001B1228) {
        D_001B1228 = ours;
        if (D_001B122C != 1) {
            int i;

            for (i = 0; i < 2; i++) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 584 words differ */
                    func_0A7488(i, D_001C73D8, 0x66F);
                } while (0);
            }
            D_001B122C = 1;
        }
    }
    if (theirs < D_001B1228) {
        D_001B1228 = theirs;
        if (D_001B122C != 0) {
            int i;

            for (i = 0; i < 2; i++) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 584 words differ */
                    func_0A7488(i, D_001C73E8, 0x66E);
                } while (0);
            }
            D_001B122C = 0;
        }
    }
    if (theirs >= ours + 2)
        func_114D50(1);
    else if (ours >= theirs + 2)
        func_114D50(0);
}
