/* RAC5 role
 * Symbol: func_11E568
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
 *   func_117030 returns the record of the current profile. That the two
 *   counters of a weapon are kills and deaths, and the names of the single
 *   counters, are inferred.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11E568; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11E568 */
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

extern ModeStats D_002D2960;
extern PageRow D_001AE410[];
extern PageRow D_001AE570[];
extern PageRow D_001AE700[];
extern PageRow D_001AE860[];
extern PageRow D_001AEA18[];

extern PlayerStats *func_117030(void);
extern void *memset(void *destination, int value, unsigned int size);

void func_11E568(void)
{
    PlayerStats *stats = func_117030();
    int mode;
    unsigned int i;

    memset(&D_002D2960, 0, sizeof(D_002D2960));
    for (mode = 0; mode < 3; mode++) {
        unsigned int *total = D_002D2960.counters;
        unsigned int *source = stats->modes[mode].counters;

        for (i = 0; i < 9; i++)
            *total++ += *source++;
    }

    D_001AE410[1].values[0] = &D_002D2960.counters[0];
    D_001AE410[2].values[0] = &D_002D2960.counters[1];
    D_001AE410[3].values[0] = &D_002D2960.counters[2];
    D_001AE410[4].values[0] = &D_002D2960.counters[3];
    D_001AE410[5].values[0] = &D_002D2960.counters[4];
    D_001AE410[6].values[0] = &D_002D2960.counters[5];

    D_001AE570[1].values[0] = &stats->modes[0].counters[0];
    D_001AE570[2].values[0] = &stats->modes[0].counters[1];
    D_001AE570[3].values[0] = &stats->modes[0].counters[2];
    D_001AE570[4].values[0] = &stats->modes[0].counters[3];
    D_001AE570[5].values[0] = &stats->modes[0].counters[4];
    D_001AE570[6].values[0] = &stats->modes[0].counters[5];
    D_001AE570[7].values[0] = &stats->modes[0].counters[7];

    D_001AE700[1].values[0] = &stats->modes[1].counters[0];
    D_001AE700[2].values[0] = &stats->modes[1].counters[1];
    D_001AE700[3].values[0] = &stats->modes[1].counters[2];
    D_001AE700[4].values[0] = &stats->modes[1].counters[3];
    D_001AE700[5].values[0] = &stats->modes[1].counters[4];
    D_001AE700[6].values[0] = &stats->modes[1].counters[5];

    D_001AE860[1].values[0] = &stats->modes[2].counters[0];
    D_001AE860[2].values[0] = &stats->modes[2].counters[1];
    D_001AE860[3].values[0] = &stats->modes[2].counters[2];
    D_001AE860[4].values[0] = &stats->modes[2].counters[3];
    D_001AE860[5].values[0] = &stats->modes[2].counters[4];
    D_001AE860[6].values[0] = &stats->modes[2].counters[5];
    D_001AE860[7].values[0] = &stats->modes[2].counters[7];
    D_001AE860[8].values[0] = &stats->modes[2].counters[8];

    D_001AEA18[1].values[0] = &stats->weapons[0].kills;
    D_001AEA18[2].values[0] = &stats->weapons[1].kills;
    D_001AEA18[3].values[0] = &stats->weapons[2].kills;
    D_001AEA18[4].values[0] = &stats->weapons[3].kills;
    D_001AEA18[5].values[0] = &stats->weapons[5].kills;
    D_001AEA18[6].values[0] = &stats->weapons[7].kills;
    D_001AEA18[7].values[0] = &stats->weapons[8].kills;
    D_001AEA18[8].values[0] = &stats->weapons[9].kills;
    D_001AEA18[9].values[0] = &stats->weapons[11].kills;
    D_001AEA18[10].values[0] = &stats->weapons[12].kills;

    D_001AEA18[1].values[1] = &stats->weapons[0].deaths;
    D_001AEA18[2].values[1] = &stats->weapons[1].deaths;
    D_001AEA18[3].values[1] = &stats->weapons[2].deaths;
    D_001AEA18[4].values[1] = &stats->weapons[3].deaths;
    D_001AEA18[5].values[1] = &stats->weapons[5].deaths;
    D_001AEA18[6].values[1] = &stats->weapons[7].deaths;
    D_001AEA18[7].values[1] = &stats->weapons[8].deaths;
    D_001AEA18[8].values[1] = &stats->weapons[9].deaths;
    D_001AEA18[9].values[1] = &stats->weapons[11].deaths;
    D_001AEA18[10].values[1] = &stats->weapons[12].deaths;
}
