/* RAC5 role
 * Symbol: func_11BA90
 * Name: SetupAirRaceVentResources
 * Kind: descriptive
 * Subsystem: Moby / AirRaceVent
 * Confidence: high
 * Behavior: Allocates six aligned 0x360-byte blocks into the slots of a
 *   global block and sets each slot's scale to -1. Clears the block's
 *   counters, builds two packed words from a table and looks up three
 *   resources by hash, setting two size fields of the first when it exists.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the level_setup callback of AirRaceVent.
 *   func_0EB458 is this module's copy of MEM_memalign and receives a source
 *   file name at D_00178F90 with line 0x226. func_100C58 looks a resource up
 *   by hash. The contents of the six blocks need their reader.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x11BA90; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x11BA90 */
typedef struct GDE_Sound GDE_Sound;

typedef struct {
    int handle;
    float scale;
    int spare;
} Slot;

typedef struct {
    char pad00[0x80];
    Slot slots[6];
    unsigned int word_C8;
    unsigned int word_CC;
    int w_D0;
    int w_D4;
    int w_D8;
    int w_DC;
    int w_E0;
    int w_E4;
    char pad_E8[0x108 - 0xE8];
    GDE_Sound *res_108;
    GDE_Sound *res_10C;
    GDE_Sound *res_110;
} Hud;

extern Hud D_002E7C08;
extern char D_00178F90[];
extern char D_001ED980[];

extern int func_0EB458(int a, int b, int c, int d, int e);
extern GDE_Sound *func_100C58(unsigned int signature);

void func_11BA90(void)
{
    int k;
    char *src;

    D_002E7C08.w_D0 = 0x12;
    D_002E7C08.w_D4 = 0;
    for (k = 0; k < 6; k++) {
        D_002E7C08.slots[k].handle = func_0EB458(0x10, 0x360, 0, (int)D_00178F90, 0x226);
        D_002E7C08.slots[k].scale = -1.0f;
        D_002E7C08.slots[k].spare = 0;
    }
    src = D_001ED980;
    D_002E7C08.word_C8 = (*(unsigned int *)(src + 0x40) << 16) | 0xE0002051U;
    D_002E7C08.word_CC = (*(unsigned int *)(src + 0x224) << 16) | 0xE0002051U;
    D_002E7C08.w_D8 = 0;
    D_002E7C08.w_DC = 0;
    D_002E7C08.w_E0 = 0;
    D_002E7C08.w_E4 = 0;
    D_002E7C08.res_108 = func_100C58(0xD423288AU);
    if (D_002E7C08.res_108 != 0) {
        *(float *)((char *)D_002E7C08.res_108 + 0x1C) = 40.0f;
        *(float *)((char *)D_002E7C08.res_108 + 0x18) = 10.0f;
    }
    D_002E7C08.res_10C = func_100C58(0x882ED1E1U);
    D_002E7C08.res_110 = func_100C58(0xCCADDF16U);
}
