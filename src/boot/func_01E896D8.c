/* RAC5 role
 * Symbol: func_01E896D8
 * Name: BuildViewMatrix
 * Kind: descriptive
 * Subsystem: Display / View
 * Confidence: high
 * Behavior: Builds a view matrix from a camera matrix. It transposes the 3
 *   by 3 part, reverses the signs of the first and third column, and stores
 *   the camera position turned into view space with the same signs. The last
 *   column becomes 0, 0, 0, 1.
 * Evidence: DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4 calls it with
 *   g_viewMat as destination. The frontend module has a copy of the same body.
 *   The meaning of the reversed axes is inferred from the signs.
 * Scope: SCUS_976.15, BOOT 0x01E896D8, one placement
 */

/* USA boot 0x01E896D8, 284 bytes. */
struct Mat4 {
    float m[4][4];
};

void func_01E896D8(struct Mat4 *out, struct Mat4 *in)
{
    const float *t = in->m[3];
    const float *r1 = in->m[1];
    const float *r2 = in->m[2];

    out->m[0][0] = -in->m[0][0];
    out->m[0][1] = in->m[1][0];
    out->m[0][2] = -in->m[2][0];
    out->m[0][3] = 0.0f;
    out->m[1][0] = -in->m[0][1];
    out->m[1][1] = in->m[1][1];
    out->m[1][2] = -in->m[2][1];
    out->m[1][3] = 0.0f;
    out->m[2][0] = -in->m[0][2];
    out->m[2][1] = in->m[1][2];
    out->m[2][2] = -in->m[2][2];
    out->m[2][3] = 0.0f;
    out->m[3][0] = in->m[0][0] * t[0] + in->m[0][1] * t[1] + in->m[0][2] * t[2];
    out->m[3][1] = -(r1[0] * t[0] + r1[1] * t[1] + r1[2] * t[2]);
    out->m[3][2] = r2[0] * t[0] + r2[1] * t[1] + r2[2] * t[2];
    out->m[3][3] = 1.0f;
}
