/* RAC5 role
 * Symbol: func_11DBF8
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
 *   func_1166A8 returns the record of the current profile. That the two
 *   counters of a weapon are kills and deaths, and the names of the single
 *   counters, are inferred.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11DBF8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11DBF8 */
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

extern ModeStats D_002E19E0;
extern PageRow D_001BC298[];
extern PageRow D_001BC3F8[];
extern PageRow D_001BC588[];
extern PageRow D_001BC6E8[];
extern PageRow D_001BC8A0[];

extern PlayerStats *func_1166A8(void);
extern void *memset(void *destination, int value, unsigned int size);

void func_11DBF8(void)
{
    PlayerStats *stats = func_1166A8();
    int mode;
    unsigned int i;

    memset(&D_002E19E0, 0, sizeof(D_002E19E0));
    for (mode = 0; mode < 3; mode++) {
        unsigned int *total = D_002E19E0.counters;
        unsigned int *source = stats->modes[mode].counters;

        for (i = 0; i < 9; i++)
            *total++ += *source++;
    }

    D_001BC298[1].values[0] = &D_002E19E0.counters[0];
    D_001BC298[2].values[0] = &D_002E19E0.counters[1];
    D_001BC298[3].values[0] = &D_002E19E0.counters[2];
    D_001BC298[4].values[0] = &D_002E19E0.counters[3];
    D_001BC298[5].values[0] = &D_002E19E0.counters[4];
    D_001BC298[6].values[0] = &D_002E19E0.counters[5];

    D_001BC3F8[1].values[0] = &stats->modes[0].counters[0];
    D_001BC3F8[2].values[0] = &stats->modes[0].counters[1];
    D_001BC3F8[3].values[0] = &stats->modes[0].counters[2];
    D_001BC3F8[4].values[0] = &stats->modes[0].counters[3];
    D_001BC3F8[5].values[0] = &stats->modes[0].counters[4];
    D_001BC3F8[6].values[0] = &stats->modes[0].counters[5];
    D_001BC3F8[7].values[0] = &stats->modes[0].counters[7];

    D_001BC588[1].values[0] = &stats->modes[1].counters[0];
    D_001BC588[2].values[0] = &stats->modes[1].counters[1];
    D_001BC588[3].values[0] = &stats->modes[1].counters[2];
    D_001BC588[4].values[0] = &stats->modes[1].counters[3];
    D_001BC588[5].values[0] = &stats->modes[1].counters[4];
    D_001BC588[6].values[0] = &stats->modes[1].counters[5];

    D_001BC6E8[1].values[0] = &stats->modes[2].counters[0];
    D_001BC6E8[2].values[0] = &stats->modes[2].counters[1];
    D_001BC6E8[3].values[0] = &stats->modes[2].counters[2];
    D_001BC6E8[4].values[0] = &stats->modes[2].counters[3];
    D_001BC6E8[5].values[0] = &stats->modes[2].counters[4];
    D_001BC6E8[6].values[0] = &stats->modes[2].counters[5];
    D_001BC6E8[7].values[0] = &stats->modes[2].counters[7];
    D_001BC6E8[8].values[0] = &stats->modes[2].counters[8];

    D_001BC8A0[1].values[0] = &stats->weapons[0].kills;
    D_001BC8A0[2].values[0] = &stats->weapons[1].kills;
    D_001BC8A0[3].values[0] = &stats->weapons[2].kills;
    D_001BC8A0[4].values[0] = &stats->weapons[3].kills;
    D_001BC8A0[5].values[0] = &stats->weapons[5].kills;
    D_001BC8A0[6].values[0] = &stats->weapons[7].kills;
    D_001BC8A0[7].values[0] = &stats->weapons[8].kills;
    D_001BC8A0[8].values[0] = &stats->weapons[9].kills;
    D_001BC8A0[9].values[0] = &stats->weapons[11].kills;
    D_001BC8A0[10].values[0] = &stats->weapons[12].kills;

    D_001BC8A0[1].values[1] = &stats->weapons[0].deaths;
    D_001BC8A0[2].values[1] = &stats->weapons[1].deaths;
    D_001BC8A0[3].values[1] = &stats->weapons[2].deaths;
    D_001BC8A0[4].values[1] = &stats->weapons[3].deaths;
    D_001BC8A0[5].values[1] = &stats->weapons[5].deaths;
    D_001BC8A0[6].values[1] = &stats->weapons[7].deaths;
    D_001BC8A0[7].values[1] = &stats->weapons[8].deaths;
    D_001BC8A0[8].values[1] = &stats->weapons[9].deaths;
    D_001BC8A0[9].values[1] = &stats->weapons[11].deaths;
    D_001BC8A0[10].values[1] = &stats->weapons[12].deaths;
}
