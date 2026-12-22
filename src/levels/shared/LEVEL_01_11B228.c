/* RAC5 role
 * Symbol: func_11B228
 * Name: RotatedBoxToBounds
 * Kind: descriptive
 * Subsystem: Math / Collision bounds
 * Confidence: high
 * Behavior: Computes the axis-aligned bounds of a rotated box. The center is
 *   transformed by three axis vectors, and the extent along each world axis is
 *   the sum of the absolute axis components times the half sizes. The lowest
 *   corner goes to the first argument and the highest to the second.
 * Evidence: The body only reads five float triples and writes two, with no
 *   calls. The caller LEVEL_01_083A50 passes a center, half sizes and three
 *   rows of a matrix. The result does not include the translation of that
 *   matrix.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x11B228, LEVEL_02.REL + 0x121570,
 *   LEVEL_03.REL + 0x119430 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x11B228 */
void func_11B228(float *low, float *high, const float *center, const float *half,
                 const float *right, const float *up, const float *front)
{
    float right_x = __builtin_fabsf(right[0]);
    float right_y = __builtin_fabsf(right[1]);
    float right_z = __builtin_fabsf(right[2]);
    float up_x = __builtin_fabsf(up[0]);
    float up_y = __builtin_fabsf(up[1]);
    float up_z = __builtin_fabsf(up[2]);
    float front_x = __builtin_fabsf(front[0]);
    float front_y = __builtin_fabsf(front[1]);
    float front_z = __builtin_fabsf(front[2]);
    float x = center[0];
    float y = center[1];
    float z = center[2];
    float width = half[0];
    float height = half[1];
    float depth = half[2];
    float extent_x = right_x * width + up_x * height + front_x * depth;
    float extent_y = right_y * width + up_y * height + front_y * depth;
    float extent_z = right_z * width + up_z * height + front_z * depth;
    float middle_x = x * right[0] + y * up[0] + z * front[0];
    float middle_y = x * right[1] + y * up[1] + z * front[1];
    float middle_z = x * right[2] + y * up[2] + z * front[2];

    low[0] = middle_x - extent_x;
    low[1] = middle_y - extent_y;
    low[2] = middle_z - extent_z;
    high[0] = middle_x + extent_x;
    high[1] = middle_y + extent_y;
    high[2] = middle_z + extent_z;
}
