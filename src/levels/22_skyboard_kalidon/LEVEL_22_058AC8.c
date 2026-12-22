/* RAC5 role
 * Symbol: func_058AC8
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_0018AD58 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_100C58 returns a sound resource for a signature, and both
 *   results are kept in the globals D_00153D70 and D_00153D74. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x058AC8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x058AC8 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_0018AD58;
extern GDE_Sound *D_00153D70, *D_00153D74;
extern GDE_Sound *func_100C58(unsigned int);

void func_058AC8(void *unused)
{
    D_0018AD58.field44 = 0;
    D_0018AD58.field2c = 0;
    D_0018AD58.field38 = 0;
    D_0018AD58.field3c = 0;
    D_0018AD58.field40 = 0;
    D_0018AD58.field45 = 0;
    D_00153D70 = func_100C58(0xbc036931U);
    D_00153D74 = func_100C58(0xa620a9d9U);
}
