/* RAC5 role
 * Symbol: func_054150
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_00239158 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_12A068 returns a sound resource for a signature, and both
 *   results are kept in the globals D_001F49F0 and D_001F49F4. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x062EC0; 15 complete USA placements
 *   share this behavior
 */

/* USA LEVEL_01.REL copy of the accepted LEVEL_15.REL source src/levels/15_giant_clank_metalis/LEVEL_15_054150.c
   (LEVEL_15.REL 0x054150), placed at 0x062EC0..+92. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_15:0x054150. Clears state fields and looks up two sound assets. */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00239158;
extern GDE_Sound *D_001F49F0, *D_001F49F4;
extern GDE_Sound *func_12A068(unsigned int);

void func_054150(void *unused)
{
    D_00239158.field44 = 0;
    D_00239158.field2c = 0;
    D_00239158.field38 = 0;
    D_00239158.field3c = 0;
    D_00239158.field40 = 0;
    D_00239158.field45 = 0;
    D_001F49F0 = func_12A068(0xbc036931U);
    D_001F49F4 = func_12A068(0xa620a9d9U);
}
