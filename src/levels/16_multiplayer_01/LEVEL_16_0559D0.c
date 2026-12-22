/* RAC5 role
 * Symbol: func_0559D0
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_001EB828 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_106E98 returns a sound resource for a signature, and both
 *   results are kept in the globals D_001A2440 and D_001A2444. The player
 *   reset function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0559D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0559D0 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_001EB828;
extern GDE_Sound *D_001A2440, *D_001A2444;
extern GDE_Sound *func_106E98(unsigned int);

void func_0559D0(void *unused)
{
    D_001EB828.field44 = 0;
    D_001EB828.field2c = 0;
    D_001EB828.field38 = 0;
    D_001EB828.field3c = 0;
    D_001EB828.field40 = 0;
    D_001EB828.field45 = 0;
    D_001A2440 = func_106E98(0xbc036931U);
    D_001A2444 = func_106E98(0xa620a9d9U);
}
