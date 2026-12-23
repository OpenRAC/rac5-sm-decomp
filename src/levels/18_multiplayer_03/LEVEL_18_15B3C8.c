/* RAC5 role
 * Symbol: func_15B3C8
 * Name: UpdateCannonCharge
 * Kind: descriptive
 * Subsystem: Multiplayer / Megacannon
 * Confidence: high
 * Behavior: Advances the charge of a multiplayer cannon for one time step.
 *   In one global mode a cannon with team byte 1 gains twice the step plus a
 *   third of that for each of its three posts held by its own team. Otherwise
 *   it gains the step for every post its team holds, loses a third of the step
 *   and is limited to the range 0 to 150. When the cannon has been full and no
 *   post is held, both players hear a line, at most once until the idle time
 *   passes 10000 or a post is held again. The function then updates the
 *   display with func_11BD20 and marks the cannon full at 150.
 * Evidence: func_158008 and func_157FF8 read an active byte and a team byte
 *   of a post. The names behind D_001D6250 and D_001D6260 are mp50_red_power
 *   and mp51_blue_power, chosen by the team byte. func_11BD20 stores the
 *   charge and the maximum per team. The meaning of the mode tested by
 *   func_111BF0 is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15B3C8; one complete USA placement
 */

/* LEVEL_18.REL:0x15B3C8 */
typedef struct {
    void *posts[3];
    char pad_0C[0xC];
    unsigned char team;
} Config;

typedef struct {
    char pad_000[0x168];
    float charge;
    char pad_16C[0x1E];
    unsigned char full;
    char pad_18B[0x5D];
    unsigned char announced;
    char pad_1E9[3];
    float idle_time;
} State;

typedef struct {
    char pad_00[0x54];
    Config *config;
    State *state;
} Cannon;

extern char D_001D6250[];
extern char D_001D6260[];

extern unsigned int func_111BF0(void);
extern unsigned char func_157FF8(void *post);
extern int func_158008(void *post);
extern void func_0A6F20(int index, int text, int id);
extern void func_11BD20(int slot, int flag, unsigned char word, float a, float b);

/* Announces a line to one player. */
#define ANNOUNCE(player, text, id) do { func_0A6F20(player, (int)text, id); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

void func_15B3C8(Cannon *cannon, float step)
{
    State *state = cannon->state;
    Config *config = cannon->config;
    unsigned int i;
    unsigned int j;
    int player;

    if (func_111BF0() != 0 && config->team == 1) {
        state->charge += step * 2.0f;
        for (i = 0; i < 3; i++) {
            void *post = config->posts[i];

            if (func_158008(post) && func_157FF8(post) == config->team)
                state->charge += step * 2.0f * 0.3333f;
        }
    } else {
        int held = 0;
        float low;
        float high;
        float *charge;

        for (j = 0; j < 3; j++) {
            void *post = config->posts[j];

            if (func_158008(post) && func_157FF8(post) == config->team) {
                held = 1;
                state->charge += step;
            }
        }
        if (state->full && !held && (!state->announced || state->idle_time > 10000.0f)) {
            for (player = 0; player < 2; player++) {
                if (config->team == 0)
                    ANNOUNCE(player, D_001D6250, 0x693);
                else
                    ANNOUNCE(player, D_001D6260, 0x694);
            }
            state->idle_time = 0.0f;
            state->announced = 1;
        } else if (state->announced && held) {
            state->announced = 0;
        }

        charge = &state->charge;
        *charge -= step / 3.0f;
        low = 0.0f;
        high = 150.0f;
        state->charge = *Clamp(&state->charge, &low, &high);
    }
    func_11BD20(config->team, 0, 30, 150.0f, state->charge);
    if (state->charge >= 150.0f && !state->full)
        state->full = 1;
}
