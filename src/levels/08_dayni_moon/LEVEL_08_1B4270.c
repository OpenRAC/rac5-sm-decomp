/* RAC5 role
 * Symbol: func_1B4270
 * Name: StartBossFightAfterMovie
 * Kind: descriptive
 * Subsystem: Bosses / Level 08
 * Confidence: medium
 * Behavior: Completion callback of a movie: starts the boss fight with the
 *   object that it receives as context.
 * Evidence: func_1B2B20 places the boss, creates its helpers and enters its
 *   first state. The state change of the boss, LEVEL_08:0x1B22A0, uses the
 *   address of this function next to two other movie callbacks.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B4270; one complete USA placement
 */

/* LEVEL_08.REL:0x1B4270 */
typedef struct Actor Actor;

extern void func_1B2B20(Actor *boss);

void func_1B4270(Actor *boss)
{
    func_1B2B20(boss);
}
