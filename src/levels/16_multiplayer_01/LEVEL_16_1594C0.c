/* RAC5 role
 * Symbol: func_1594C0
 * Name: UpdateLevelMP01Controller
 * Kind: descriptive
 * Subsystem: Multiplayer / Level controller
 * Confidence: medium
 * Behavior: Per-frame update of the controller of the first multiplayer
 *   level. It counts the match clock down to zero, shows it when func_112E38
 *   allows and ends the match when it runs out. It creates the two marker
 *   objects after a few frames, updates both teams' goals with func_159A10
 *   and, for each player, returns the goal of his team to mode 0 when no
 *   teammate carries anything. It shows two one-time hints per player and
 *   announces the first use of either station. When the team in D_001BDC28 has
 *   four points, or two more than an other team that has at least two, it ends
 *   the match in that team's favour. Returns nothing.
 * Evidence: The class callback table names this slot
 *   LevelMP01Controller::update, and the accepted controller of the second
 *   multiplayer level has the same clock, hint and announcement structure. The
 *   goal records are 0xEC bytes with a point count at 0xE0 and a mode at 0xE8.
 *   That the counts are points and that the word at 0x5D8 of a player marks a
 *   carried object is inferred from their use.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1594C0; one complete USA placement
 */

/* LEVEL_16.REL:0x1594C0 */
typedef struct {
    char pad00[0xE0];
    unsigned int points;
    char padE4[4];
    unsigned int mode;
} Goal;

typedef struct Object Object;

typedef struct {
    Goal goals[2];
    Object *markers[2];
    unsigned char finished;
    char pad1E1[3];
    float timer;
} State;

typedef struct {
    char pad000[0xF4];
    int slot;
    char pad0F8[4];
    int team;
    char pad100[0x4D8];
    int carried;
    char pad5DC[0x54C];
    float health;
} Player;

typedef struct {
    Player *user;
} Station;

typedef struct {
    Object *stations[2];
} Params;

struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x0E];
    Params *params;
    void *state;
    char pad5C[0x14];
    float time;
};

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

extern Table *D_001B48A0;
extern unsigned int D_001BDC28;
extern unsigned char D_001BDC30[2];
extern unsigned int D_001BDC40;
extern char D_001CCC80[];
extern char D_001D4DC8[];
extern char D_001D4DE0[];
extern char D_001D4DF8[];

extern Object *func_06F830(Entry *entry, unsigned int key, char *tag, int flags);
extern int func_0A1F18(int slot, int id);
extern int func_0A2180(int slot, char *text, int id, unsigned int mask);
extern void func_0A57E0(unsigned char mode, float value);
extern void func_0A7F48(int index, char *text, int id);
extern Player *func_112CE8(int index);
extern unsigned int func_112E38(void);
extern void func_115438(int a, int b, int c, int d);
extern void func_1155F0(int team);
extern void func_159A10(Goal *goal, int index, Object *marker);

static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ void KeepAbove(float *value, float *low, float limit)
{
    *low = limit;
    *value = *Larger(low, value);
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001B48A0->count; i++) {
        if (D_001B48A0->entries[i].id == id)
            return &D_001B48A0->entries[i];
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int id, unsigned int key, char *tag, int flags)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_06F830(entry, key, tag, flags);
}

void func_1594C0(Object *object, float seconds)
{
    Params *params = object->params;
    State *state = object->state;
    float low;
    float zero;
    unsigned int slot;
    unsigned int team;
    unsigned int i;

    object->time += seconds;
    state->timer -= seconds;
    zero = 0.0f;
    KeepAbove(&state->timer, &low, zero);
    if (func_112E38()) {
        func_0A57E0(30, state->timer);
        if (state->timer <= 0.0f) {
            func_115438(1, 0, 90, 1);
            return;
        }
    }
    for (slot = 0; slot < 2; slot++) {
        if (state->markers[slot] == 0) {
            if (++D_001BDC40 >= 7) {
                Object *marker = Spawn(0x0EC2F48F, 0x0EC2F48F, D_001CCC80, 0xFF);

                state->markers[slot] = marker;
            }
        }
    }
    for (team = 0; team < 2; team++)
        func_159A10(&state->goals[team], team, state->markers[team]);
    for (i = 0; i < 2; i++) {
        Player *player = func_112CE8(i);
        Goal *goal;

        if (player == 0)
            continue;
        goal = &state->goals[player->team];
        if (player->carried == 0 && goal->mode >= 2 && goal->mode != 5) {
            unsigned int j;

            for (j = 0; j < 2; j++) {
                Player *other = func_112CE8(j);

                if (other == 0 || other == player || other->team != player->team)
                    continue;
                if (other->carried)
                    break;
            }
            if (j == 2)
                goal->mode = 0;
        }
        if (object->time > 5.0f && func_0A1F18(player->slot - 1, -0x5D) == 0) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 24 of 283 words differ */
                func_0A2180(player->slot - 1, D_001D4DC8, -0x5D, 0xFFFFFFFF);
            } while (0);
        }
        if (func_0A1F18(player->slot - 1, -0x61) == 0 && player->health > 75.0f)
            func_0A2180(player->slot - 1, D_001D4DE0, -0x61, 0xFFFFFFFF);
        if (D_001BDC30[i] == 0) {
            if ((params->stations[0]->mode != 0 && ((Station *)params->stations[0]->state)->user == player) ||
                (params->stations[1]->mode != 0 && ((Station *)params->stations[1]->state)->user == player)) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 24 of 283 words differ */
                    func_0A7F48(player->slot - 1, D_001D4DF8, 0x685);
                } while (0);
                D_001BDC30[i] = 1;
            }
        }
    }
    if (state->finished == 0 && D_001BDC28 != 0xFFFFFFFF) {
        Goal *behind = D_001BDC28 != 0 ? &state->goals[0] : &state->goals[1];
        Goal *ahead = &state->goals[D_001BDC28];

        if (behind->points < 2 ? ahead->points >= 4 : ahead->points >= behind->points + 2) {
            func_1155F0(D_001BDC28);
            state->finished = 1;
        }
    }
}
