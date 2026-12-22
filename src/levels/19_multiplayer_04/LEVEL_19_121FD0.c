/* RAC5 role
 * Symbol: func_121FD0
 * Name: OpenPlayerSetupScreen
 * Kind: inferred
 * Subsystem: Multiplayer / Player setup menu
 * Confidence: medium
 * Behavior: When the current screen is not 0x31 it copies the two
 *   17-character name lines of the selected player record into D_002E1F90 and
 *   D_002E1FA8, clears two scroll counters and advances the entry list once
 *   for every base entry plus the count of that player. On screen 0x31 it only
 *   advances the list once for every base entry. In both cases it sets the
 *   state word to 9, the menu selection to 2 and clears three item flags.
 * Evidence: func_0A9F78 returns the current screen number, func_096570
 *   copies the name text and func_121C98 is called once per entry counted by
 *   D_001B5E04 and the player record. That this is the setup screen rather
 *   than another profile list is inferred from the record layout only.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x121FD0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x121FD0 */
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

extern PlayerTable *D_001A2C38;
extern SetupSelection *D_001E0228;
extern unsigned int D_001B5E04;
extern unsigned int D_001BCCF8;
extern unsigned int D_001BCCFC;
extern MenuItem D_001BCD18;
extern MenuItem D_001BCE00;
extern Menu D_001BD0D0;
extern unsigned int D_001BD178;
extern unsigned int D_002E1F88;
extern char D_002E1F90[];
extern char D_002E1FA8[];

extern char *func_096570(char *destination, const char *source, unsigned int count);
extern unsigned int func_0A9F78(void);
extern void func_11E7D0(void);
extern void func_11FC80(void);
extern void func_121C98(void);

void func_121FD0(void)
{
    if (func_0A9F78() != 0x31) {
        const char *name;
        unsigned int index;
        func_11FC80();
        name = (const char *)D_001A2C38 + (D_001E0228->player_index * sizeof(PlayerSetup) + 4);
        func_096570(D_002E1F90, name, 17);
        name = (const char *)D_001A2C38 + (D_001E0228->player_index * sizeof(PlayerSetup) + 4);
        func_096570(D_002E1FA8, name + 17, 17);
        D_001BD178 = 0;
        D_001BCCF8 = 0;
        func_11E7D0();

        for (index = 0; index < D_001B5E04 + D_001A2C38->players[D_001E0228->player_index].count; ++index)
            func_121C98();
    } else {
        unsigned int index;

        func_11E7D0();
        for (index = 0; index < D_001B5E04; ++index)
            func_121C98();
    }
    D_001BCD18.enabled = 0;
    D_001BCE00.enabled = 0;
    D_002E1F88 = 9;
    D_001BCCFC = 0;
    D_001BD0D0.selection = 2;
}
