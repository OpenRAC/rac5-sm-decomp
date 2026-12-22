/* RAC5 role
 * Symbol: func_06FA70
 * Name: TransformJointPosition
 * Kind: descriptive
 * Subsystem: Animation / Joint query
 * Confidence: high
 * Behavior: Writes the scaled position of a joint of an object to the output
 *   vector with func_06F9E0, then transforms that vector in place by the
 *   matrix at the start of the object.
 * Evidence: func_0FE030 is the body named VEC_MulMat4Vec3 and takes the
 *   output, the matrix and the input vector. func_06F9E0 takes the object, the
 *   output and the joint index. The original name is unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x06FA70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x06FA70 */
extern void func_06F9E0(void *, float *, int);
extern void func_0FE030(float *, void *, float *);

void func_06FA70(void *obj, float *vec, int id)
{
    func_06F9E0(obj, vec, id);
    func_0FE030(vec, obj, vec);
}
