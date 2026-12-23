/* RAC5 role
 * Symbol: func_1684E0
 * Name: UpdatePowerCellCanister
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cells
 * Confidence: high
 * Behavior: Updates a power cell canister in three states. It waits until
 *   enough cells are stored or the game already reports it as taken, and until
 *   then gives a hint to a player of its team who is within 3 units and
 *   carries nothing. Then it creates five beams and leads one beam from slot
 *   to slot until the next slot is empty or all are used. When the second
 *   player exists it takes the larger cell count of its counterpart, updates
 *   the gauge and, once at level value 2, tells both team players through
 *   func_0A2180 after 3 seconds.
 * Evidence: The body is the update callback of the class PowerCellCanister;
 *   func_168B80 compares the cell count with the table D_001D68F8, func_168C20
 *   gives the next slot in use, func_05E8C0 starts a beam between two slot
 *   points and func_0A2180 shows a player message. The meaning of the player
 *   field at 0x5D8 (nothing carried) is inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1684E0; one complete USA placement
 */

/* LEVEL_16.REL:0x1684E0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    signed char state;
    char pad31[0x3C - 0x31];
} Beam;

typedef struct {
    int team;
    int index;
    int slots[6];
    char *game;
} Definition;

typedef struct {
    int field_00;
    int field_04;
    Beam *beams[5];
    Vec3 points[6];
    int gauge;
    unsigned char level;
    unsigned char cells;
    unsigned char slot;
    unsigned char announce;
    unsigned char last_slot;
    unsigned char announced;
} Data;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x45 - 0x3C];
    unsigned char state;
    unsigned char phase;
    char pad47[0x54 - 0x47];
    Definition *definition;
    Data *data;
    char *effect;
    char pad60[0x6C - 0x60];
    unsigned int color;
    float time;
} Object;

typedef struct {
    char pad000[0x30];
    Vec3 position;
    char pad03C[0xF4 - 0x3C];
    int number;
    int field_F8;
    int team;
    char pad100[0x5D8 - 0x100];
    int carried;
} Player;

extern unsigned char D_001D68F8[];
extern char D_001BE028[];
extern char D_001CCD48[];
extern char D_001D6850[];
extern char D_001D6868[];
extern char D_001D6970[];

extern int func_168B80(Object *object);
extern unsigned int func_112E38(void);
extern int func_1599A8(char *game, int index);
extern void func_1361F8(char *effect);
extern Beam *func_05E878(void);
extern Player *func_112CE8(int index);
extern int func_0A1F18(int slot, int key);
extern int func_0A2180(int slot, char *voice, int key, unsigned int time);
extern Object *func_1599E8(char *game, int index, int team);
extern void func_11D978(float value, float limit, int gauge);
extern void func_0CBE68(Vec3 *point, char *range, int count);
extern unsigned int func_168C20(Object *object);
extern int func_168C98(Object *object);
extern void func_05E8C0(Beam *beam, char *source, Vec3 *from, Vec3 *to, char *settings);
extern void func_05E970(Beam *beam);
extern void func_168D58(Object *object);

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline const unsigned char *Max(const unsigned char *a, const unsigned char *b)
{
    return *a < *b ? b : a;
}

static inline void UpdateBeams(Data *data)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (data->beams[i]->state != 3)
            func_05E970(data->beams[i]);
    }
}

void func_1684E0(Object *object, float elapsed)
{
    Data *data = object->data;
    Definition *definition = object->definition;
    unsigned int i;

    if (object->state == 0) {
        if (func_168B80(object) || (func_112E38() && func_1599A8(definition->game, definition->index))) {
            func_1361F8(object->effect);
            object->color = 0xFF00FF00;
            if (definition->slots[0] != 0) {
                object->state = 1;
                object->phase = 2;
                for (i = 0; i < 5; i++)
                    data->beams[i] = func_05E878();
            } else {
                object->state = 2;
                object->phase = 3;
            }
        } else if (data->cells == 0) {
            for (i = 0; i < 2; i++) {
                Player *player = func_112CE8(i);

                if (player != 0 && !func_0A1F18(i, -49) && player->carried == 0 && player->team == definition->team
                    && DistanceSquared(&object->position, &player->position) < 9.0f)
                    func_0A2180(i, D_001D6850, -49, 0xFFFFFFFF);
            }
        }
        if (func_112E38()) {
            Object *other = func_1599E8(definition->game, definition->index, definition->team);

            data->cells = *Max(&other->data->cells, &data->cells);
            if (definition->team == 0) {
                func_11D978(data->cells, D_001D68F8[data->level], data->gauge);
                if (func_168B80(object) && data->announced == 0 && D_001D68F8[data->level] == 2) {
                    data->announced = 1;
                    data->announce = 1;
                    object->time = 0.0f;
                }
            }
        }
    } else if (object->state == 1) {
        object->time += elapsed;
        if (object->phase == 2) {
            func_0CBE68(&data->points[data->slot], D_001D6970, 1);
            if (func_168C20(object) == 0 || func_168C98(object) == func_168C20(object))
                object->state = 2;
            object->phase = 0;
        } else if (object->phase == 0) {
            unsigned int slot = data->slot;
            unsigned int next = func_168C20(object);

            func_05E8C0(data->beams[slot], D_001BE028, &data->points[slot], &data->points[next], D_001CCD48);
            object->phase = 1;
            data->last_slot = slot;
        } else if (object->phase == 1) {
            if (data->beams[data->slot]->state == 1) {
                object->phase = 2;
                data->slot = func_168C20(object);
            }
        }
        UpdateBeams(data);
        if (data->announce != 0 && object->time > 3.0f) {
            unsigned int j;

            for (j = 0; j < 2; j++) {
                Player *player = func_112CE8(j);

                if (player != 0 && player->team == definition->team) {
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 16 of 302 words differ */
                        func_0A2180(player->number - 1, D_001D6868, -98, 0xFFFFFFFF);
                    } while (0);
                }
            }
        }
    } else if (object->state == 2) {
        if (object->phase != 3)
            UpdateBeams(data);
    }
    func_168D58(object);
}
