/* RAC5 role
 * Symbol: func_05F008
 * Name: TransformJointPosition
 * Kind: descriptive
 * Subsystem: Animation / Joint query
 * Confidence: high
 * Behavior: Writes the scaled position of a joint of an object to the output
 *   vector with func_05EF78, then transforms that vector in place by the
 *   matrix at the start of the object.
 * Evidence: func_0DC938 is the body named VEC_MulMat4Vec3 and takes the
 *   output, the matrix and the input vector. func_05EF78 takes the object, the
 *   output and the joint index. The original name is unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x05F008; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x05F008 */
extern void func_05EF78(void *, float *, int);
extern void func_0DC938(float *, void *, float *);

void func_05F008(void *obj, float *vec, int id)
{
    func_05EF78(obj, vec, id);
    func_0DC938(vec, obj, vec);
}
