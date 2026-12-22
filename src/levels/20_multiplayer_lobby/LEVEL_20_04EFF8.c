/* RAC5 role
 * Symbol: func_04EFF8
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_00143158 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_0DEBE0 returns a sound resource for a signature, and both
 *   results are kept in the globals D_00104B20 and D_00104B24. The player
 *   reset function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x04EFF8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x04EFF8 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00143158;
extern GDE_Sound *D_00104B20, *D_00104B24;
extern GDE_Sound *func_0DEBE0(unsigned int);

void func_04EFF8(void *unused)
{
    D_00143158.field44 = 0;
    D_00143158.field2c = 0;
    D_00143158.field38 = 0;
    D_00143158.field3c = 0;
    D_00143158.field40 = 0;
    D_00143158.field45 = 0;
    D_00104B20 = func_0DEBE0(0xbc036931U);
    D_00104B24 = func_0DEBE0(0xa620a9d9U);
}
