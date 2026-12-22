/* RAC5 role
 * Symbol: func_05C510
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_00205058 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_11FB68 returns a sound resource for a signature, and both
 *   results are kept in the globals D_001C5670 and D_001C5674. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x05C510; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x05C510 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00205058;
extern GDE_Sound *D_001C5670, *D_001C5674;
extern GDE_Sound *func_11FB68(unsigned int);

void func_05C510(void *unused)
{
    D_00205058.field44 = 0;
    D_00205058.field2c = 0;
    D_00205058.field38 = 0;
    D_00205058.field3c = 0;
    D_00205058.field40 = 0;
    D_00205058.field45 = 0;
    D_001C5670 = func_11FB68(0xbc036931U);
    D_001C5674 = func_11FB68(0xa620a9d9U);
}
