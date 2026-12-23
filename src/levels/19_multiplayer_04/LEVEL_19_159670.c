/* RAC5 role
 * Symbol: func_159670
 * Name: UpdateUnitCapture
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: medium
 * Behavior: Compares the capture progress of the two sides. It runs the
 *   capture step of every unit, ends the match when a side has captured six,
 *   and otherwise announces a change of the leading side to both players and a
 *   clear lead of two or more.
 * Evidence: func_15D298 returns the capture step of a unit, func_158EE0 with
 *   4 ends the match, func_0A7820 shows a text for each player with the side
 *   names D_001D5EC0 and D_001D5ED0, and func_115CD8 announces the leader. The
 *   caller at LEVEL_19:0x158EBC is the match controller update.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x159670; one complete USA placement
 */

/* LEVEL_19.REL:0x159670 */
typedef struct {
    char pad_00[0x64];
    unsigned int flags_64;
} Unit;

typedef struct {
    Unit *first_00[2];
    Unit *second_08[2];
} Sides;

typedef struct {
    char pad_00[8];
    int leader_08;
} State;

typedef struct {
    char pad_00[0x54];
    Sides *sides_54;
    State *state_58;
} Object;

extern char D_001D5EC0[];
extern char D_001D5ED0[];
extern unsigned char func_15D298(Unit *unit);
extern void func_158EE0(Object *object, unsigned char state);
extern void func_115D68(int side);
extern void func_115CD8(int side);
extern void func_0A7820(int index, char *name, int text);

void func_159670(Object *object)
{
    Sides *sides = object->sides_54;
    State *state = object->state_58;
    unsigned int first = 0;
    unsigned int second = 0;
    int leader;
    int i;

    for (i = 0; i < 2; i++) {
        if (sides->first_00[i] != 0 && (sides->first_00[i]->flags_64 & 6))
            sides->first_00[i] = 0;
        if (sides->first_00[i] != 0)
            first += func_15D298(sides->first_00[i]);
        else
            first += 3;
        if (sides->second_08[i] != 0 && (sides->second_08[i]->flags_64 & 6))
            sides->second_08[i] = 0;
        if (sides->second_08[i] != 0)
            second += func_15D298(sides->second_08[i]);
        else
            second += 3;
    }
    if (first >= 6) {
        state->leader_08 = 0;
        func_158EE0(object, 4);
        return;
    }
    if (second >= 6) {
        state->leader_08 = 1;
        func_158EE0(object, 4);
        return;
    }
    leader = -1;
    if (first < second)
        leader = 1;
    else if (second < first)
        leader = 0;
    if (first >= second + 2)
        func_115D68(0);
    else if (second >= first + 2)
        func_115D68(1);
    if (leader >= 0 && leader != state->leader_08) {
        int player;

        state->leader_08 = leader;
        for (player = 0; player < 2; player++) {
            if (state->leader_08 != 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 6 of 116 words differ */
                    func_0A7820(player, D_001D5EC0, 0x66F);
                } while (0);
            } else {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 4 of 116 words differ */
                    func_0A7820(player, D_001D5ED0, 0x66E);
                } while (0);
            }
        }
        func_115CD8(state->leader_08);
    }
}
