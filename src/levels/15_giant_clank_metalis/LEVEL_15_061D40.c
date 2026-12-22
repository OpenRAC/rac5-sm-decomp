/* RAC5 role
 * Symbol: func_061D40
 * Name: TransformJointPosition
 * Kind: descriptive
 * Subsystem: Animation / Joint query
 * Confidence: high
 * Behavior: Writes the scaled position of a joint of an object to the output
 *   vector with func_061CB0, then transforms that vector in place by the
 *   matrix at the start of the object.
 * Evidence: func_0EAA88 is the body named VEC_MulMat4Vec3 and takes the
 *   output, the matrix and the input vector. func_061CB0 takes the object, the
 *   output and the joint index. The original name is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x061D40, LEVEL_21.REL + 0x061D40; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x061D40 */
extern void func_061CB0(void *, float *, int);
extern void func_0EAA88(float *, void *, float *);

void func_061D40(void *obj, float *vec, int id)
{
    func_061CB0(obj, vec, id);
    func_0EAA88(vec, obj, vec);
}
