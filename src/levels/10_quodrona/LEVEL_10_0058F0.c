/* RAC5 role
 * Symbol: func_0058F0
 * Name: SubtractViewOffset
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Writes the source point minus a view offset to the destination.
 *   The offset is computed by func_005820 from the third argument and the
 *   scale.
 * Evidence: func_005820 combines the given vector with the forward axis of
 *   the camera, each times a stored length and the scale. The camera functions
 *   pass a point, a base point, a direction and a scale.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0058F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0058F0 */
typedef struct {
    float f00;
    float f04;
    float f08;
} V3;

void func_005820(V3 *a0, void *a1, float s);

void func_0058F0(V3 *a0, V3 *a1, void *a2, float s)
{
    V3 v;

    func_005820(&v, a2, s);
    a0->f00 = a1->f00 - v.f00;
    a0->f04 = a1->f04 - v.f04;
    a0->f08 = a1->f08 - v.f08;
}
