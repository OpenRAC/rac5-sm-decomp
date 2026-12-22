/* RAC5 role
 * Symbol: func_1300B8
 * Name: ForwardKeyframeSample
 * Kind: descriptive
 * Subsystem: Animation / Keyframe interpolation
 * Confidence: high
 * Behavior: Passes its five arguments to func_130148, which writes a blended
 *   position, direction and third vector for a cursor on a keyframe track.
 *   Returns nothing.
 * Evidence: func_130148 reads a frame index and a time offset from the fifth
 *   argument and the frame table from the fourth. This function adds no work
 *   of its own; the meaning of the third vector is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1300B8, LEVEL_21.REL + 0x1300B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1300B8 */
extern void func_130148(float *position, float *direction, float *third, void *track, void *cursor);

void func_1300B8(float *position, float *direction, float *third, void *track, void *cursor) {
    func_130148(position, direction, third, track, cursor);
}
