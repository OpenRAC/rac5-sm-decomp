/* RAC5 role
 * Symbol: func_1232B8
 * Name: BlendMatrixRotation
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Writes a matrix whose rotation lies between two source matrices
 *   and whose position is that of the first one. Below a factor of 1 it
 *   converts both rotations to quaternions, interpolates them and converts the
 *   result back; from 1 on it copies the rotation of the second matrix.
 * Evidence: func_123068 converts a matrix to a quaternion, func_122D10 is
 *   the body named Quat_Slerp and func_122ED8 the one named
 *   Quat_ConvertToMatrix. The position is saved first, so the output may be
 *   one of the sources. The callers and their purpose are not described here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1232B8; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_01:0x1232B8 -- blends two orientations by slerp when the factor is below one, else copies the target; keeps the source position. */

struct Rot1232B8 {
    float m[12];
};

struct Mat1232B8 {
    struct Rot1232B8 r;
    float p[3];
};

void func_123068(float *q, struct Mat1232B8 *m);
void func_122D10(float *out, float *a, float *b, float t);
void func_122ED8(struct Mat1232B8 *m, float *q);

static __inline__ void vcopy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_1232B8(struct Mat1232B8 *dst, struct Mat1232B8 *src, struct Mat1232B8 *other, float t)
{
    float pos[3];
    float qa[4];
    float qb[4];
    float qc[4];

    vcopy(pos, src->p);
    if (t < 1.0f) {
        func_123068(qa, src);
        func_123068(qb, other);
        func_122D10(qc, qa, qb, t);
        func_122ED8(dst, qc);
    } else {
        dst->r = other->r;
    }
    vcopy(dst->p, pos);
}
