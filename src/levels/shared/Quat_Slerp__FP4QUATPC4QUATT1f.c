/* RAC5 role
 * Symbol: Quat_Slerp__FP4QUATPC4QUATT1f
 * Name: Quat_Slerp
 * Kind: recovered
 * Subsystem: Math / Quaternions
 * Confidence: high
 * Behavior: Interpolates between two quaternions at parameter t on the
 *   shorter arc: the first quaternion is negated when the dot product is
 *   negative. Uses spherical weights, or linear weights when the two rotations
 *   are nearly equal, and writes the four components of the result.
 * Evidence: The boot symbol table names the boot address, and the level
 *   copies have the same bytes apart from addresses. acosf and sinf supply the
 *   spherical weights, and the limit on 1 minus the dot product is 0.0001.
 * Scope: SCUS_976.15, BOOT 0x01E77C80 and LEVEL_01.REL + 0x122D10, one
 *   placement in the boot and one in each of the 20 level modules that hold it
 */

/* Boot routine at 0x01E77C80 and 20 level copies, 416 bytes each. The
 * structure was read from the game program. The style of the quaternion code
 * in RAC1 was compared: lombyte-
 * depot/src/math/rotations/rotate_vector_by_quaternion.c and the caller
 * func_001FA5C8(out, from, to, t) in game/camera.c of rac1-decomp have the
 * same four arguments.
 */
typedef struct { float x, y, z, w; } QUAT;

extern float acosf(float);
extern float sinf(float);

void Quat_Slerp__FP4QUATPC4QUATT1f(QUAT *out, const QUAT *a, const QUAT *b, float t)
{
    float q[4];
    float dot = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
    float c0, c1;

    if (dot < 0.0f) {
        q[0] = -a->x;
        q[1] = -a->y;
        q[2] = -a->z;
        q[3] = -a->w;
        dot = -dot;
    } else {
        q[0] = a->x;
        q[1] = a->y;
        q[2] = a->z;
        q[3] = a->w;
    }
    if (0.0001f < 1.0f - dot) {
        float theta = acosf(dot);
        float s = sinf(theta);
        c0 = sinf((1.0f - t) * theta) / s;
        c1 = sinf(t * theta) / s;
    } else {
        c0 = 1.0f - t;
        c1 = t;
    }
    out->x = c0 * q[0] + c1 * b->x;
    out->y = c0 * q[1] + c1 * b->y;
    out->z = c0 * q[2] + c1 * b->z;
    out->w = c0 * q[3] + c1 * b->w;
}
