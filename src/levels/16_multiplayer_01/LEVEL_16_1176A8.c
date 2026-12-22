/* RAC5 role
 * Symbol: func_1176A8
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
 * Evidence: D_002DFC38 is a four-by-four table read by row, by column and on
 *   the diagonal for the player's slot; func_115588 is compared with the
 *   player's team; func_112E00 selects one of three totals; D_002DFDD0 and
 *   D_002DFE30 hold 24 weapon counters each. That the table counts
 *   eliminations and what the two weapon counters measure is inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1176A8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1176A8 */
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

extern Session D_001E4090;
extern unsigned char D_001B84E0;
extern int D_002DFC38[4][4];
extern int D_002DFC78[4];
extern int D_002DFCB8[4];
extern int D_002DFCC8[4];
extern int D_002DFDD0[24];
extern int D_002DFE30[24];

extern PlayerStats *func_117678(void);
extern int func_1154D8(void);
extern int func_115598(void);
extern unsigned int func_1154C8(void);
extern unsigned int func_115588(void);
extern unsigned int func_112E00(void);

static __inline__ void AddObjectives(ModeStats *total, int a, int b)
{
    total->objective_a += a;
    total->objective_b += b;
}

void func_1176A8(void)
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

    stats = func_117678();
    session = &D_001E4090;
    slot = session->slot;
    won = 0;
    lost = 0;
    if (func_1154D8()) {
        return;
    }
    if (stats == 0) {
        return;
    }
    if (D_001B84E0 && (unsigned int)func_115598() < 2) {
        return;
    }
    self = D_002DFC38[slot][slot];
    for (j = 0; j < 4; j++) {
        suffered += D_002DFC38[j][slot];
    }
    for (j = 0; j < 4; j++) {
        scored += D_002DFC38[slot][j];
    }
    scored -= self;
    suffered += D_002DFC78[slot];
    if (func_1154C8() == 0) {
        if (func_115588() == session->team) {
            won = 1;
        } else if (func_115588() != -1) {
            lost = 1;
        }
    }
    switch ((int)func_112E00()) {
    case 0:
        total = &stats->mode[0];
        total->objective_a += D_002DFCB8[slot];
        break;
    case 1:
        total = &stats->mode[1];
        break;
    case 2:
        total = &stats->mode[2];
        AddObjectives(total, D_002DFCB8[slot], D_002DFCC8[slot]);
        break;
    }
    total->wins += won;
    total->losses += lost;
    total->suffered += suffered;
    total->scored += scored;
    total->self += self;
    weapon = stats->weapon;
    for (k = 0; k < 16; k++) {
        weapon[k][0] += D_002DFDD0[k];
        weapon[k][1] += D_002DFE30[k];
    }
    weapon[6][0] += D_002DFDD0[15];
    weapon[9][0] += D_002DFDD0[16];
    weapon[7][0] += D_002DFDD0[17];
    weapon[14][0] += D_002DFDD0[18];
    weapon[12][0] += D_002DFDD0[19];
    weapon[12][0] += D_002DFDD0[20];
    weapon[11][0] += D_002DFDD0[21];
    weapon[11][0] += D_002DFDD0[22];
    weapon[5][0] += D_002DFDD0[23];
    weapon[6][1] += D_002DFE30[15];
    weapon[9][1] += D_002DFE30[16];
    weapon[7][1] += D_002DFE30[17];
    weapon[14][1] += D_002DFE30[18];
    weapon[12][1] += D_002DFE30[19];
    weapon[12][1] += D_002DFE30[20];
    weapon[11][1] += D_002DFE30[21];
    weapon[11][1] += D_002DFE30[22];
    weapon[5][1] += D_002DFE30[23];
}
