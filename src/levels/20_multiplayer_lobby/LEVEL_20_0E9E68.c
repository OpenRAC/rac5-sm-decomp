/* RAC5 role
 * Symbol: func_0E9E68
 * Name: AddMatchToPlayerStats
 * Kind: descriptive
 * Subsystem: Multiplayer / Statistics
 * Confidence: medium
 * Behavior: Adds the counters of a finished match to the saved statistics of
 *   the local player. It does nothing while fewer than the required players
 *   took part or when no record is available. It adds a win or a loss, the
 *   points scored against and received from the other slots, the
 *   self-inflicted ones and the objective counters to the totals of the
 *   current game mode, then the two counters of every weapon, folding the
 *   upgraded weapon numbers into their base weapons.
 * Evidence: D_00203190 is a four-by-four table read by row, by column and on
 *   the diagonal for the player's slot; func_0E7E88 is compared with the
 *   player's team; func_0E5970 selects one of three totals; D_00203328 and
 *   D_00203388 hold 24 weapon counters each. That the table counts
 *   eliminations and what the two weapon counters measure is inferred.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E9E68; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E9E68 */
typedef struct {
    int pad0;
    int wins;
    int losses;
    int scored;
    int suffered;
    int self;
    int pad18;
    int objective_a;
    int objective_b;
} ModeStats;

typedef struct {
    char pad0[8];
    ModeStats mode[3];
    int weapon[16][2];
} PlayerStats;

typedef struct {
    unsigned char pad00[0xF8];
    int slot;
    int team;
} Session;

extern Session D_0013BA10;
extern unsigned char D_0011AB80;
extern int D_00203190[4][4];
extern int D_002031D0[4];
extern int D_00203210[4];
extern int D_00203220[4];
extern int D_00203328[24];
extern int D_00203388[24];

extern PlayerStats *func_0E9E38(void);
extern int func_0E7E20(void);
extern int func_0E7E98(void);
extern unsigned int func_0E7E10(void);
extern unsigned int func_0E7E88(void);
extern unsigned int func_0E5970(void);

static __inline__ void AddObjectives(ModeStats *total, int a, int b)
{
    total->objective_a += a;
    total->objective_b += b;
}

void func_0E9E68(void)
{
    ModeStats *total = 0;
    int scored = 0;
    int suffered = 0;
    int won;
    int lost;
    int self;
    int slot;
    unsigned int j;
    unsigned int k;
    PlayerStats *stats;
    int (*weapon)[2];
    Session *session;

    stats = func_0E9E38();
    session = &D_0013BA10;
    slot = session->slot;
    won = 0;
    lost = 0;
    if (func_0E7E20()) {
        return;
    }
    if (stats == 0) {
        return;
    }
    if (D_0011AB80 && (unsigned int)func_0E7E98() < 2) {
        return;
    }
    self = D_00203190[slot][slot];
    for (j = 0; j < 4; j++) {
        suffered += D_00203190[j][slot];
    }
    for (j = 0; j < 4; j++) {
        scored += D_00203190[slot][j];
    }
    scored -= self;
    suffered += D_002031D0[slot];
    if (func_0E7E10() == 0) {
        if (func_0E7E88() == session->team) {
            won = 1;
        } else if (func_0E7E88() != -1) {
            lost = 1;
        }
    }
    switch ((int)func_0E5970()) {
    case 0:
        total = &stats->mode[0];
        total->objective_a += D_00203210[slot];
        break;
    case 1:
        total = &stats->mode[1];
        break;
    case 2:
        total = &stats->mode[2];
        AddObjectives(total, D_00203210[slot], D_00203220[slot]);
        break;
    }
    total->wins += won;
    total->losses += lost;
    total->suffered += suffered;
    total->scored += scored;
    total->self += self;
    weapon = stats->weapon;
    for (k = 0; k < 16; k++) {
        weapon[k][0] += D_00203328[k];
        weapon[k][1] += D_00203388[k];
    }
    weapon[6][0] += D_00203328[15];
    weapon[9][0] += D_00203328[16];
    weapon[7][0] += D_00203328[17];
    weapon[14][0] += D_00203328[18];
    weapon[12][0] += D_00203328[19];
    weapon[12][0] += D_00203328[20];
    weapon[11][0] += D_00203328[21];
    weapon[11][0] += D_00203328[22];
    weapon[5][0] += D_00203328[23];
    weapon[6][1] += D_00203388[15];
    weapon[9][1] += D_00203388[16];
    weapon[7][1] += D_00203388[17];
    weapon[14][1] += D_00203388[18];
    weapon[12][1] += D_00203388[19];
    weapon[12][1] += D_00203388[20];
    weapon[11][1] += D_00203388[21];
    weapon[11][1] += D_00203388[22];
    weapon[5][1] += D_00203388[23];
}
