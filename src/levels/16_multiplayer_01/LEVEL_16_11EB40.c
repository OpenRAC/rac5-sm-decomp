/* RAC5 role
 * Symbol: func_11EB40
 * Name: BindStatisticsPages
 * Kind: descriptive
 * Subsystem: Multiplayer / Statistics
 * Confidence: high
 * Behavior: Prepares the statistics pages. It clears a total of nine
 *   counters, adds the three rows of the player's record to it, and then
 *   writes into five page tables the addresses of the counters that their rows
 *   show: the totals, the rows of the three game modes, and two counters for
 *   each of ten weapons. Returns nothing.
 * Evidence: The accepted caller LEVEL_16:0x11F210 runs this body before it
 *   opens the page. The first words of the table rows are text numbers, and
 *   func_117678 returns the record of the current profile. That the two
 *   counters of a weapon are kills and deaths, and the names of the single
 *   counters, are inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11EB40; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11EB40 */
typedef struct {
    unsigned int counters[9];
} ModeStats;

typedef struct {
    unsigned int kills;
    unsigned int deaths;
} WeaponStats;

typedef struct {
    char pad00[8];
    ModeStats modes[3];
    WeaponStats weapons[13];
} PlayerStats;

typedef struct {
    unsigned int label;
    unsigned int *values[2];
    char pad0C[0x20];
} PageRow;

extern ModeStats D_002E1660;
extern PageRow D_001BAE18[];
extern PageRow D_001BAF78[];
extern PageRow D_001BB108[];
extern PageRow D_001BB268[];
extern PageRow D_001BB420[];

extern PlayerStats *func_117678(void);
extern void *memset(void *destination, int value, unsigned int size);

void func_11EB40(void)
{
    PlayerStats *stats = func_117678();
    int mode;
    unsigned int i;

    memset(&D_002E1660, 0, sizeof(D_002E1660));
    for (mode = 0; mode < 3; mode++) {
        unsigned int *total = D_002E1660.counters;
        unsigned int *source = stats->modes[mode].counters;

        for (i = 0; i < 9; i++)
            *total++ += *source++;
    }

    D_001BAE18[1].values[0] = &D_002E1660.counters[0];
    D_001BAE18[2].values[0] = &D_002E1660.counters[1];
    D_001BAE18[3].values[0] = &D_002E1660.counters[2];
    D_001BAE18[4].values[0] = &D_002E1660.counters[3];
    D_001BAE18[5].values[0] = &D_002E1660.counters[4];
    D_001BAE18[6].values[0] = &D_002E1660.counters[5];

    D_001BAF78[1].values[0] = &stats->modes[0].counters[0];
    D_001BAF78[2].values[0] = &stats->modes[0].counters[1];
    D_001BAF78[3].values[0] = &stats->modes[0].counters[2];
    D_001BAF78[4].values[0] = &stats->modes[0].counters[3];
    D_001BAF78[5].values[0] = &stats->modes[0].counters[4];
    D_001BAF78[6].values[0] = &stats->modes[0].counters[5];
    D_001BAF78[7].values[0] = &stats->modes[0].counters[7];

    D_001BB108[1].values[0] = &stats->modes[1].counters[0];
    D_001BB108[2].values[0] = &stats->modes[1].counters[1];
    D_001BB108[3].values[0] = &stats->modes[1].counters[2];
    D_001BB108[4].values[0] = &stats->modes[1].counters[3];
    D_001BB108[5].values[0] = &stats->modes[1].counters[4];
    D_001BB108[6].values[0] = &stats->modes[1].counters[5];

    D_001BB268[1].values[0] = &stats->modes[2].counters[0];
    D_001BB268[2].values[0] = &stats->modes[2].counters[1];
    D_001BB268[3].values[0] = &stats->modes[2].counters[2];
    D_001BB268[4].values[0] = &stats->modes[2].counters[3];
    D_001BB268[5].values[0] = &stats->modes[2].counters[4];
    D_001BB268[6].values[0] = &stats->modes[2].counters[5];
    D_001BB268[7].values[0] = &stats->modes[2].counters[7];
    D_001BB268[8].values[0] = &stats->modes[2].counters[8];

    D_001BB420[1].values[0] = &stats->weapons[0].kills;
    D_001BB420[2].values[0] = &stats->weapons[1].kills;
    D_001BB420[3].values[0] = &stats->weapons[2].kills;
    D_001BB420[4].values[0] = &stats->weapons[3].kills;
    D_001BB420[5].values[0] = &stats->weapons[5].kills;
    D_001BB420[6].values[0] = &stats->weapons[7].kills;
    D_001BB420[7].values[0] = &stats->weapons[8].kills;
    D_001BB420[8].values[0] = &stats->weapons[9].kills;
    D_001BB420[9].values[0] = &stats->weapons[11].kills;
    D_001BB420[10].values[0] = &stats->weapons[12].kills;

    D_001BB420[1].values[1] = &stats->weapons[0].deaths;
    D_001BB420[2].values[1] = &stats->weapons[1].deaths;
    D_001BB420[3].values[1] = &stats->weapons[2].deaths;
    D_001BB420[4].values[1] = &stats->weapons[3].deaths;
    D_001BB420[5].values[1] = &stats->weapons[5].deaths;
    D_001BB420[6].values[1] = &stats->weapons[7].deaths;
    D_001BB420[7].values[1] = &stats->weapons[8].deaths;
    D_001BB420[8].values[1] = &stats->weapons[9].deaths;
    D_001BB420[9].values[1] = &stats->weapons[11].deaths;
    D_001BB420[10].values[1] = &stats->weapons[12].deaths;
}
