/* RAC5 role
 * Symbol: func_120720
 * Name: OpenPlayerSetupScreen
 * Kind: inferred
 * Subsystem: Multiplayer / Player setup menu
 * Confidence: medium
 * Behavior: When the current screen is not 0x31 it copies the two
 *   17-character name lines of the selected player record into D_002E2190 and
 *   D_002E21A8, clears two scroll counters and advances the entry list once
 *   for every base entry plus the count of that player. On screen 0x31 it only
 *   advances the list once for every base entry. In both cases it sets the
 *   state word to 9, the menu selection to 2 and clears three item flags.
 * Evidence: func_0A9678 returns the current screen number, func_095CF0
 *   copies the name text and func_1203E8 is called once per entry counted by
 *   D_001B6104 and the player record. That this is the setup screen rather
 *   than another profile list is inferred from the record layout only.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x120720; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x120720 */
typedef struct {
    unsigned int mode;
    char name_lines[2][17];
    unsigned char unknown_26[2];
    unsigned int count;
    unsigned char unknown_2C[0x5CC];
} PlayerSetup;

typedef struct {
    unsigned char unknown[0x174];
    unsigned int player_index;
} SetupSelection;

typedef struct {
    unsigned char unknown[0xCC];
    unsigned char enabled;
} MenuItem;

typedef struct {
    unsigned char unknown[8];
    int selection;
} Menu;

typedef struct {
    PlayerSetup players[4];
} PlayerTable;

extern PlayerTable *D_001A2F38;
extern SetupSelection *D_001E0428;
extern unsigned int D_001B6104;
extern unsigned int D_001BD000;
extern unsigned int D_001BD004;
extern MenuItem D_001BD020;
extern MenuItem D_001BD108;
extern Menu D_001BD3D8;
extern unsigned int D_001BD480;
extern unsigned int D_002E2188;
extern char D_002E2190[];
extern char D_002E21A8[];

extern char *func_095CF0(char *destination, const char *source, unsigned int count);
extern unsigned int func_0A9678(void);
extern void func_11CF20(void);
extern void func_11E3D0(void);
extern void func_1203E8(void);

void func_120720(void)
{
    if (func_0A9678() != 0x31) {
        const char *name;
        unsigned int index;
        func_11E3D0();
        name = (const char *)D_001A2F38 + (D_001E0428->player_index * sizeof(PlayerSetup) + 4);
        func_095CF0(D_002E2190, name, 17);
        name = (const char *)D_001A2F38 + (D_001E0428->player_index * sizeof(PlayerSetup) + 4);
        func_095CF0(D_002E21A8, name + 17, 17);
        D_001BD480 = 0;
        D_001BD000 = 0;
        func_11CF20();

        for (index = 0; index < D_001B6104 + D_001A2F38->players[D_001E0428->player_index].count; ++index)
            func_1203E8();
    } else {
        unsigned int index;

        func_11CF20();
        for (index = 0; index < D_001B6104; ++index)
            func_1203E8();
    }
    D_001BD020.enabled = 0;
    D_001BD108.enabled = 0;
    D_002E2188 = 9;
    D_001BD004 = 0;
    D_001BD3D8.selection = 2;
}
