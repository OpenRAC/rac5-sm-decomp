/* RAC5 role
 * Symbol: func_05FAC0
 * Name: ResetPlayerPartSounds
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears six fields of the record D_002208D8 and looks up two
 *   sounds by their signatures. The argument, the player in the known caller,
 *   is not read.
 * Evidence: func_123000 returns a sound resource for a signature, and both
 *   results are kept in the globals D_001DE7F0 and D_001DE7F4. The player
 *   start-up function calls this function with the player, between the reset
 *   functions of other player parts. Which part the record belongs to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x05FAC0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x05FAC0 */
typedef struct GDE_Sound GDE_Sound;
typedef struct {
    char pad00[0x2c];
    int field2c;
    char pad30[8];
    int field38, field3c, field40;
    unsigned char field44, field45;
} State;

extern State D_002208D8;
extern GDE_Sound *D_001DE7F0, *D_001DE7F4;
extern GDE_Sound *func_123000(unsigned int);

void func_05FAC0(void *unused)
{
    D_002208D8.field44 = 0;
    D_002208D8.field2c = 0;
    D_002208D8.field38 = 0;
    D_002208D8.field3c = 0;
    D_002208D8.field40 = 0;
    D_002208D8.field45 = 0;
    D_001DE7F0 = func_123000(0xbc036931U);
    D_001DE7F4 = func_123000(0xa620a9d9U);
}
