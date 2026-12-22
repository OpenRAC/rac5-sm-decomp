/* RAC5 role
 * Symbol: func_16BD30
 * Name: IsHeroInGuardVolume
 * Kind: inferred
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Tests whether the position returned by func_0198F0 lies inside
 *   the trigger volume of a creature and returns the result.
 * Evidence: The volume is at 0x10 of the parameter record at 0x54, and
 *   func_082088 tests a point against a volume. The mode update of the
 *   creature leaves its modes when the result is 0. That the position is that
 *   of the hero is an inference.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16BD30; one complete USA placement
 */

/* LEVEL_05.REL:0x16BD30 */
extern void *func_0198F0(void);
struct TriggerVolume;
extern int func_082088(const struct TriggerVolume *volume, const float *point);

int func_16BD30(char *record)
{
    char *nested = *(char **)(record + 0x54);
    void *result = func_0198F0();
    return func_082088((const struct TriggerVolume *)(*(void **)(nested + 0x10)), result);
}
