/* RAC5 role
 * Symbol: func_054150
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_00181288 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_0EDE90 returns a sound resource for a signature, and both
 *   results are kept in the globals D_00149670 and D_00149674. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x054150, LEVEL_21.REL + 0x054150; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x054150 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00181288;
extern GDE_Sound *D_00149670, *D_00149674;
extern GDE_Sound *func_0EDE90(unsigned int);

void func_054150(void *unused)
{
    D_00181288.field44 = 0;
    D_00181288.field2c = 0;
    D_00181288.field38 = 0;
    D_00181288.field3c = 0;
    D_00181288.field40 = 0;
    D_00181288.field45 = 0;
    D_00149670 = func_0EDE90(0xbc036931U);
    D_00149674 = func_0EDE90(0xa620a9d9U);
}
