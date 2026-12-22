/* RAC5 role
 * Symbol: func_063BB0
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_0024EA58 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_12D068 returns a sound resource for a signature, and both
 *   results are kept in the globals D_00208CF0 and D_00208CF4. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x063BB0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x063BB0 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_0024EA58;
extern GDE_Sound *D_00208CF0, *D_00208CF4;
extern GDE_Sound *func_12D068(unsigned int);

void func_063BB0(void *unused)
{
    D_0024EA58.field44 = 0;
    D_0024EA58.field2c = 0;
    D_0024EA58.field38 = 0;
    D_0024EA58.field3c = 0;
    D_0024EA58.field40 = 0;
    D_0024EA58.field45 = 0;
    D_00208CF0 = func_12D068(0xbc036931U);
    D_00208CF4 = func_12D068(0xa620a9d9U);
}
