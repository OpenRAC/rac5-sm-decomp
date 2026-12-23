/* RAC5 role
 * Symbol: func_1161A8
 * Name: UpdateTeamLead
 * Kind: descriptive
 * Subsystem: Multiplayer / Team score
 * Confidence: medium
 * Behavior: Checks one team of a match. When its score passes the best score
 *   so far and it is not the leading team yet, both players hear and read that
 *   the blue or the red team leads and the team becomes the leader; the best
 *   score is stored. An early win is tested every time. When a score limit is
 *   set and reached, the team is made the leader and the match is ended. If
 *   none of the four players of the team is present, the team is marked with
 *   flag 4.
 * Evidence: The strings at D_001D0B38 and D_001D0B48 are mp07_blue_lead and
 *   mp06_red_lead. func_115CD8 stores the leading team, func_1167E8 tests an
 *   early win, func_115BB0 latches the end of the match and func_0A7820 plays
 *   a voice file and shows a text on a player's hint line. The sibling
 *   LEVEL_16:0x115860 does the same for single players. The meaning of flag 2
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1161A8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1161A8 */
typedef struct {
    char pad00[0xF4];
    void *actor;
} Player;

typedef struct {
    int id;
    Player *players[4];
    unsigned int flags;
    int score;
} Team;

extern int D_001B94CC;
extern int D_001B94D0;
extern int D_001B94E4;
extern char D_001D0B38[];
extern char D_001D0B48[];

extern void func_0A7820(int player, int sound, int text);

/* Plays a team sound and shows its text on the hint line of one player. */
#define SHOW_HINT(player, sound, text) do { func_0A7820((player), (int)(sound), (text)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 35 of 95 words differ */

extern void func_115BB0(int over, int a1, int delay, int a3);
extern void func_115CD8(int leader);
extern int func_1167E8(void);

void func_1161A8(Team *team)
{
    int i;
    unsigned int j;

    if (!(team->flags & 2)) {
        return;
    }
    if (team->flags & 4) {
        return;
    }
    if (D_001B94CC < team->score) {
        if (team->id != D_001B94D0) {
            for (i = 0; i < 2; i++) {
                if (team->id != 0) {
                    SHOW_HINT(i, D_001D0B38, 0x66F);
                } else {
                    SHOW_HINT(i, D_001D0B48, 0x66E);
                }
            }
            func_115CD8(team->id);
        }
        D_001B94CC = team->score;
    }
    func_1167E8();
    if (D_001B94E4 != 0 && team->score >= D_001B94E4) {
        func_115CD8(team->id);
        func_115BB0(1, 0, 0x5A, 0);
    }
    for (j = 0; j < 4; j++) {
        if (team->players[j] != 0 && team->players[j]->actor != 0) {
            break;
        }
    }
    if (j == 4) {
        team->flags |= 4;
    }
}
