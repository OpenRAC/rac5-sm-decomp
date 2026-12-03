/* USA boot. Reset the shrink transition camera and advance its timer.
 * Return the matrix that the transition camera callback forwards. */
typedef struct MATRIX4 { float m[16]; } MATRIX4;
extern const MATRIX4 g_identityMatrix;
extern MATRIX4 D_01F67BC0;
extern float D_01EF0664;

MATRIX4 *MCPTRANS_SHRINK_UpdateCamera__Ff(float dt) {
    D_01F67BC0 = g_identityMatrix;
    D_01EF0664 += dt;
    return &D_01F67BC0;
}
