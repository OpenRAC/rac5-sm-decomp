/* RAC5 role
 * Symbol: MCPTRANS_UpdateStarStreaks__Fv
 * Name: MCPTRANS_UpdateStarStreaks
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Measures the angle between the reversed star direction
 *   D_01F66F00 and the vector D_01F66F50. Unless the flag D_01EDE35C is set
 *   and the angle is above 40 degrees, it copies the position of the camera
 *   matrix, gives the streaks their drag motion when the angle is below that
 *   limit, and passes the position to func_01E6BF80. Returns nothing.
 * Evidence: The boot symbol table names this address. D_01F66C40 is the
 *   matrix that MCPTRANS_UpdateCamera__Ff builds, and
 *   GCSPAR_StreckSetDragMotion__FRC4VEC3 receives the direction. func_01E6BF80
 *   has no symbol; it builds a particle box around the position.
 * Scope: SCUS_976.15, BOOT 0x01E6A1E0, one placement
 */

/* USA boot 0x01E6A1E0, 268 bytes. */
/* The float array gives the components by index. */
struct VEC3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

struct VEC4 {
    float x, y, z, w;
};

struct MATRIX4 {
    VEC4 rows[4];
};

extern "C" {
extern VEC3 D_01F66F00;
extern VEC3 D_01F66F50;
extern MATRIX4 D_01F66C40;
extern unsigned char D_01EDE35C;
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalized);
extern void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *motion);
extern void func_01E6BF80(const VEC3 *position);
}

extern "C" void MCPTRANS_UpdateStarStreaks__Fv(void)
{
    VEC3 backward;
    float angle;

    backward.x = -D_01F66F00.x;
    backward.y = -D_01F66F00.y;
    backward.z = -D_01F66F00.z;
    angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&D_01F66F50, &backward, 0);
    if (!D_01EDE35C || !(angle > 0.69813174f)) {
        VEC3 position = {{{ D_01F66C40.rows[3].x, D_01F66C40.rows[3].y, D_01F66C40.rows[3].z }}};

        if (angle < 0.69813174f)
            GCSPAR_StreckSetDragMotion__FRC4VEC3(&D_01F66F00);
        func_01E6BF80(&position);
    }
}
