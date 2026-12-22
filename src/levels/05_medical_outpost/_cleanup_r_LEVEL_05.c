/* RAC5 role
 * Symbol: _cleanup_r
 * Name: IsReferencePointInVolume
 * Kind: descriptive
 * Subsystem: Triggers / Volumes
 * Confidence: medium
 * Behavior: Tests whether the fixed point D_0021B860 lies inside a trigger
 *   volume and returns the result of func_082088.
 * Evidence: The called function tests a point against a trigger volume. The
 *   symbol name of this function comes from the reference build and does not
 *   describe it. A class update uses the result to decide whether its sound
 *   runs. What the fixed point stands for is not proven here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x019A28; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x019A28 */
extern char D_0021B860[];
struct TriggerVolume;
extern int func_082088(const struct TriggerVolume *volume, const float *point);

int _cleanup_r(void *value)
{
    return func_082088((const struct TriggerVolume *)value, (const float *)D_0021B860);
}
