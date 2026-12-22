/* RAC5 role
 * Symbol: func_05FC80
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_00225ED8 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_1206C0 returns a sound resource for a signature, and both
 *   results are kept in the globals D_001E38F0 and D_001E38F4. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x05FC80; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x05FC80 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_00225ED8;
extern GDE_Sound *D_001E38F0, *D_001E38F4;
extern GDE_Sound *func_1206C0(unsigned int);

void func_05FC80(void *unused)
{
    D_00225ED8.field44 = 0;
    D_00225ED8.field2c = 0;
    D_00225ED8.field38 = 0;
    D_00225ED8.field3c = 0;
    D_00225ED8.field40 = 0;
    D_00225ED8.field45 = 0;
    D_001E38F0 = func_1206C0(0xbc036931U);
    D_001E38F4 = func_1206C0(0xa620a9d9U);
}
