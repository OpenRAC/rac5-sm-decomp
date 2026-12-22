/* RAC5 role
 * Symbol: _cleanup_r
 * Name: IsReferencePointInVolume
 * Kind: descriptive
 * Subsystem: Triggers / Volumes
 * Confidence: medium
 * Behavior: Tests whether the fixed point D_00245460 lies inside a trigger
 *   volume and returns the result of func_086800.
 * Evidence: The called function tests a point against a trigger volume. The
 *   symbol name of this function comes from the reference build and does not
 *   describe it. A class update uses the result to decide whether its sound
 *   runs. What the fixed point stands for is not proven here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x01AB50; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x01AB50 */
extern char D_00245460[];
struct TriggerVolume;
extern int func_086800(const struct TriggerVolume *volume, const float *point);

int _cleanup_r(void *value)
{
    return func_086800((const struct TriggerVolume *)value, (const float *)D_00245460);
}
