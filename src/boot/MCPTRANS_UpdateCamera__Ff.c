/* RAC5 role
 * Symbol: MCPTRANS_UpdateCamera__Ff
 * Name: MCPTRANS_UpdateCamera
 * Kind: recovered
 * Subsystem: Memory card screen / Transitions
 * Confidence: high
 * Behavior: Advances the common transition camera by one time step. Raises or
 *   lowers a blend factor between 0 and 1, moves the camera direction toward
 *   its goal by that share and rebuilds the camera matrix from the normalized
 *   direction. The position comes from a stored vector in transition state 1
 *   and is the origin otherwise. Returns the matrix.
 * Evidence: The boot symbol table names this address.
 *   VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3 builds the first two rows.
 *   MCPTRANS_SHRINK_UpdateCamera__Ff also returns its matrix.
 * Scope: SCUS_976.15, BOOT 0x01E69F78, one placement
 */

/* USA boot 0x01E69F78, 612 bytes. Helper names are descriptive. The state test
 * is a small inline predicate and the rows are written through inline helpers.
 */
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct MATRIX4 {
    VEC4 v[4];
} MATRIX4;
extern float D_01EF036C;
extern float D_01EDE344;
extern unsigned char D_01F66FE0;
extern float D_01F66FDC;
extern VEC3 D_01F66FD0;
extern VEC3 D_01F66F00;
extern MATRIX4 D_01F66C40;
extern int transition_state;
extern VEC4 D_01EF05D0;
extern float sqrtf(float);

static inline void Copy3(VEC3 *d, const VEC3 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Copy4(VEC4 *d, const VEC4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline int IsState1(void) {
    return transition_state == 1;
}

static inline void Set4(VEC4 *d, float x, float y, float z, float w) {
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *, VEC3 *, const VEC3 *);

MATRIX4 *MCPTRANS_UpdateCamera__Ff(float dt) {
    VEC3 step;
    VEC3 diff;
    VEC3 dir;
    float s;
    float inv;
    dt = dt * D_01EF036C;
    D_01EDE344 += dt;
    if (D_01F66FE0 != 0) {
        D_01F66FDC += dt * 0.2f;
        if (D_01F66FDC > 1.0f)
            D_01F66FDC = 1.0f;
    } else {
        D_01F66FDC -= dt * 0.2f;
        if (D_01F66FDC < 0.0f)
            D_01F66FDC = 0.0f;
    }
    diff.x = D_01F66F00.x - D_01F66FD0.x;
    diff.y = D_01F66F00.y - D_01F66FD0.y;
    diff.z = D_01F66F00.z - D_01F66FD0.z;
    s = dt * D_01F66FDC;
    step.x = s * diff.x;
    step.y = s * diff.y;
    step.z = s * diff.z;
    D_01F66FD0.x = step.x + D_01F66FD0.x;
    D_01F66FD0.y = step.y + D_01F66FD0.y;
    D_01F66FD0.z = step.z + D_01F66FD0.z;
    dir = D_01F66FD0;
    inv = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    dir.x = inv * dir.x;
    dir.y = inv * dir.y;
    dir.z = inv * dir.z;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&D_01F66C40.v[0], (VEC3 *)&D_01F66C40.v[1], &dir);
    Copy3((VEC3 *)&D_01F66C40.v[2], &dir);
    if (!IsState1())
        Set4(&D_01F66C40.v[3], 0.0f, 0.0f, 0.0f, 1.0f);
    else
        Copy4(&D_01F66C40.v[3], &D_01EF05D0);
    return &D_01F66C40;
}
