/* RAC5 role
 * Symbol: func_0E8330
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
 * Evidence: The strings at D_001309A8 and D_001309B8 are mp07_blue_lead and
 *   mp06_red_lead. func_0E7E60 stores the leading team, func_0E8970 tests an
 *   early win, func_0E7D80 latches the end of the match and func_092498 plays
 *   a voice file and shows a text on a player's hint line. The sibling
 *   LEVEL_16:0x115860 does the same for single players. The meaning of flag 2
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E8330; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E8330 */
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

extern int D_0011A9F4;
extern int D_0011A9F8;
extern int D_0011AA0C;
extern char D_001309A8[];
extern char D_001309B8[];

extern void func_092498(int player, int sound, int text);

/* Plays a team sound and shows its text on the hint line of one player. */
#define SHOW_HINT(player, sound, text) do { func_092498((player), (int)(sound), (text)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 35 of 95 words differ */

extern void func_0E7D80(int over, int a1, int delay, int a3);
extern void func_0E7E60(int leader);
extern int func_0E8970(void);

void func_0E8330(Team *team)
{
    int i;
    unsigned int j;

    if (!(team->flags & 2)) {
        return;
    }
    if (team->flags & 4) {
        return;
    }
    if (D_0011A9F4 < team->score) {
        if (team->id != D_0011A9F8) {
            for (i = 0; i < 2; i++) {
                if (team->id != 0) {
                    SHOW_HINT(i, D_001309A8, 0x66F);
                } else {
                    SHOW_HINT(i, D_001309B8, 0x66E);
                }
            }
            func_0E7E60(team->id);
        }
        D_0011A9F4 = team->score;
    }
    func_0E8970();
    if (D_0011AA0C != 0 && team->score >= D_0011AA0C) {
        func_0E7E60(team->id);
        func_0E7D80(1, 0, 0x5A, 0);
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
