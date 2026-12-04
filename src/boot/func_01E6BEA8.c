/* SCUS_976.15 boot 0x01E6BEA8. Gets a named bone matrix, adjusts source Z when the transition
 * state is zero, then multiplies, scales and offsets the result. Keep the
 * source mutation, the two destination update passes and the final W of 1.
 * SN link under pinned, as=pinned, -O2 -G0: 216 body bytes exact.
 * The transform is also written by the transition animation code.
 */
typedef struct Matrix4 {
    float row[4][4];
} Matrix4;

typedef struct {
    float x, y, z;
} VEC3;

extern unsigned int mcptrans_textState;
extern VEC3 D_01F66F00;
extern float D_01F66F20[3];
extern Matrix4 D_01F66F30;

extern char *ANIM_GetBoneMatrix__FUib(unsigned int index, int useNames);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(
    Matrix4 *out, const Matrix4 *left, const Matrix4 *right);

void func_01E6BEA8(Matrix4 *out, unsigned int bone_index)
{
    Matrix4 *bone = (Matrix4 *)ANIM_GetBoneMatrix__FUib(bone_index, 1);

    if (mcptrans_textState == 0)
        bone->row[3][2] += 0.3f;
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(out, bone, &D_01F66F30);

    out->row[3][0] *= D_01F66F20[0];
    out->row[3][1] *= D_01F66F20[1];
    out->row[3][2] *= D_01F66F20[2];
    out->row[3][0] += D_01F66F00.x;
    out->row[3][1] += D_01F66F00.y;
    out->row[3][2] += D_01F66F00.z;
    out->row[3][3] = 1.0f;
}
