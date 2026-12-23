/* RAC5 role
 * Symbol: func_0F0C40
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
 *   func_0E9E38 returns the record of the current profile. That the two
 *   counters of a weapon are kills and deaths, and the names of the single
 *   counters, are inferred.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F0C40; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F0C40 */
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

extern ModeStats D_00204BB8;
extern PageRow D_0011D4B8[];
extern PageRow D_0011D618[];
extern PageRow D_0011D7A8[];
extern PageRow D_0011D908[];
extern PageRow D_0011DAC0[];

extern PlayerStats *func_0E9E38(void);
extern void *memset(void *destination, int value, unsigned int size);

void func_0F0C40(void)
{
    PlayerStats *stats = func_0E9E38();
    int mode;
    unsigned int i;

    memset(&D_00204BB8, 0, sizeof(D_00204BB8));
    for (mode = 0; mode < 3; mode++) {
        unsigned int *total = D_00204BB8.counters;
        unsigned int *source = stats->modes[mode].counters;

        for (i = 0; i < 9; i++)
            *total++ += *source++;
    }

    D_0011D4B8[1].values[0] = &D_00204BB8.counters[0];
    D_0011D4B8[2].values[0] = &D_00204BB8.counters[1];
    D_0011D4B8[3].values[0] = &D_00204BB8.counters[2];
    D_0011D4B8[4].values[0] = &D_00204BB8.counters[3];
    D_0011D4B8[5].values[0] = &D_00204BB8.counters[4];
    D_0011D4B8[6].values[0] = &D_00204BB8.counters[5];

    D_0011D618[1].values[0] = &stats->modes[0].counters[0];
    D_0011D618[2].values[0] = &stats->modes[0].counters[1];
    D_0011D618[3].values[0] = &stats->modes[0].counters[2];
    D_0011D618[4].values[0] = &stats->modes[0].counters[3];
    D_0011D618[5].values[0] = &stats->modes[0].counters[4];
    D_0011D618[6].values[0] = &stats->modes[0].counters[5];
    D_0011D618[7].values[0] = &stats->modes[0].counters[7];

    D_0011D7A8[1].values[0] = &stats->modes[1].counters[0];
    D_0011D7A8[2].values[0] = &stats->modes[1].counters[1];
    D_0011D7A8[3].values[0] = &stats->modes[1].counters[2];
    D_0011D7A8[4].values[0] = &stats->modes[1].counters[3];
    D_0011D7A8[5].values[0] = &stats->modes[1].counters[4];
    D_0011D7A8[6].values[0] = &stats->modes[1].counters[5];

    D_0011D908[1].values[0] = &stats->modes[2].counters[0];
    D_0011D908[2].values[0] = &stats->modes[2].counters[1];
    D_0011D908[3].values[0] = &stats->modes[2].counters[2];
    D_0011D908[4].values[0] = &stats->modes[2].counters[3];
    D_0011D908[5].values[0] = &stats->modes[2].counters[4];
    D_0011D908[6].values[0] = &stats->modes[2].counters[5];
    D_0011D908[7].values[0] = &stats->modes[2].counters[7];
    D_0011D908[8].values[0] = &stats->modes[2].counters[8];

    D_0011DAC0[1].values[0] = &stats->weapons[0].kills;
    D_0011DAC0[2].values[0] = &stats->weapons[1].kills;
    D_0011DAC0[3].values[0] = &stats->weapons[2].kills;
    D_0011DAC0[4].values[0] = &stats->weapons[3].kills;
    D_0011DAC0[5].values[0] = &stats->weapons[5].kills;
    D_0011DAC0[6].values[0] = &stats->weapons[7].kills;
    D_0011DAC0[7].values[0] = &stats->weapons[8].kills;
    D_0011DAC0[8].values[0] = &stats->weapons[9].kills;
    D_0011DAC0[9].values[0] = &stats->weapons[11].kills;
    D_0011DAC0[10].values[0] = &stats->weapons[12].kills;

    D_0011DAC0[1].values[1] = &stats->weapons[0].deaths;
    D_0011DAC0[2].values[1] = &stats->weapons[1].deaths;
    D_0011DAC0[3].values[1] = &stats->weapons[2].deaths;
    D_0011DAC0[4].values[1] = &stats->weapons[3].deaths;
    D_0011DAC0[5].values[1] = &stats->weapons[5].deaths;
    D_0011DAC0[6].values[1] = &stats->weapons[7].deaths;
    D_0011DAC0[7].values[1] = &stats->weapons[8].deaths;
    D_0011DAC0[8].values[1] = &stats->weapons[9].deaths;
    D_0011DAC0[9].values[1] = &stats->weapons[11].deaths;
    D_0011DAC0[10].values[1] = &stats->weapons[12].deaths;
}
