/* RAC5 role
 * Symbol: func_064910
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_00253968 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_1364E8 returns a sound resource for a signature, and both
 *   results are kept in the globals D_0020DEB0 and D_0020DEB4. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x064910; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x064910 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00253968;
extern GDE_Sound *D_0020DEB0, *D_0020DEB4;
extern GDE_Sound *func_1364E8(unsigned int);

void func_064910(void *unused)
{
    D_00253968.field44 = 0;
    D_00253968.field2c = 0;
    D_00253968.field38 = 0;
    D_00253968.field3c = 0;
    D_00253968.field40 = 0;
    D_00253968.field45 = 0;
    D_0020DEB0 = func_1364E8(0xbc036931U);
    D_0020DEB4 = func_1364E8(0xa620a9d9U);
}
