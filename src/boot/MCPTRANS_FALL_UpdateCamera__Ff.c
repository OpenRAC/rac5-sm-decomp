/* USA boot. Reset the fall transition camera and advance its timer.
 * Return the matrix that the transition camera callback forwards. */
typedef struct MATRIX4 { float m[16]; } MATRIX4;
extern const MATRIX4 g_identityMatrix;
extern MATRIX4 D_01F67CC8;
extern float D_01EF071C;

MATRIX4 *MCPTRANS_FALL_UpdateCamera__Ff(float dt) {
    D_01F67CC8 = g_identityMatrix;
    D_01EF071C += dt;
    return &D_01F67CC8;
}
