/* RAC5 role
 * Symbol: func_1166D8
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
 * Evidence: D_002DFFB8 is a four-by-four table read by row, by column and on
 *   the diagonal for the player's slot; func_114330 is compared with the
 *   player's team; func_111BB8 selects one of three totals; D_002E0150 and
 *   D_002E01B0 hold 24 weapon counters each. That the table counts
 *   eliminations and what the two weapon counters measure is inferred.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1166D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1166D8 */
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

extern Session D_001E4410;
extern unsigned char D_001B9960;
extern int D_002DFFB8[4][4];
extern int D_002DFFF8[4];
extern int D_002E0038[4];
extern int D_002E0048[4];
extern int D_002E0150[24];
extern int D_002E01B0[24];

extern PlayerStats *func_1166A8(void);
extern int func_114280(void);
extern int func_114340(void);
extern unsigned int func_114270(void);
extern unsigned int func_114330(void);
extern unsigned int func_111BB8(void);

static __inline__ void AddObjectives(ModeStats *total, int a, int b)
{
    total->objective_a += a;
    total->objective_b += b;
}

void func_1166D8(void)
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

    stats = func_1166A8();
    session = &D_001E4410;
    slot = session->slot;
    won = 0;
    lost = 0;
    if (func_114280()) {
        return;
    }
    if (stats == 0) {
        return;
    }
    if (D_001B9960 && (unsigned int)func_114340() < 2) {
        return;
    }
    self = D_002DFFB8[slot][slot];
    for (j = 0; j < 4; j++) {
        suffered += D_002DFFB8[j][slot];
    }
    for (j = 0; j < 4; j++) {
        scored += D_002DFFB8[slot][j];
    }
    scored -= self;
    suffered += D_002DFFF8[slot];
    if (func_114270() == 0) {
        if (func_114330() == session->team) {
            won = 1;
        } else if (func_114330() != -1) {
            lost = 1;
        }
    }
    switch ((int)func_111BB8()) {
    case 0:
        total = &stats->mode[0];
        total->objective_a += D_002E0038[slot];
        break;
    case 1:
        total = &stats->mode[1];
        break;
    case 2:
        total = &stats->mode[2];
        AddObjectives(total, D_002E0038[slot], D_002E0048[slot]);
        break;
    }
    total->wins += won;
    total->losses += lost;
    total->suffered += suffered;
    total->scored += scored;
    total->self += self;
    weapon = stats->weapon;
    for (k = 0; k < 16; k++) {
        weapon[k][0] += D_002E0150[k];
        weapon[k][1] += D_002E01B0[k];
    }
    weapon[6][0] += D_002E0150[15];
    weapon[9][0] += D_002E0150[16];
    weapon[7][0] += D_002E0150[17];
    weapon[14][0] += D_002E0150[18];
    weapon[12][0] += D_002E0150[19];
    weapon[12][0] += D_002E0150[20];
    weapon[11][0] += D_002E0150[21];
    weapon[11][0] += D_002E0150[22];
    weapon[5][0] += D_002E0150[23];
    weapon[6][1] += D_002E01B0[15];
    weapon[9][1] += D_002E01B0[16];
    weapon[7][1] += D_002E01B0[17];
    weapon[14][1] += D_002E01B0[18];
    weapon[12][1] += D_002E01B0[19];
    weapon[12][1] += D_002E01B0[20];
    weapon[11][1] += D_002E01B0[21];
    weapon[11][1] += D_002E01B0[22];
    weapon[5][1] += D_002E01B0[23];
}
