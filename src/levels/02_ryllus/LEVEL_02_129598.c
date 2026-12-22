/* RAC5 role
 * Symbol: func_129598
 * Name: BlendMatrixRotation
 * Kind: descriptive
 * Subsystem: Vector math / Quaternion
 * Confidence: high
 * Behavior: Writes a matrix whose rotation lies between two source matrices
 *   and whose position is that of the first one. Below a factor of 1 it
 *   converts both rotations to quaternions, interpolates them and converts the
 *   result back; from 1 on it copies the rotation of the second matrix.
 * Evidence: func_129388 converts a matrix to a quaternion, func_129058 is
 *   the body named Quat_Slerp and func_129220 the one named
 *   Quat_ConvertToMatrix. The position is saved first, so the output may be
 *   one of the sources. The callers and their purpose are not described here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x129598; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_02:0x129598 -- placement copy of LEVEL_01_1232B8.c: blends two orientations by slerp when the factor is below one, else copies the target; keeps the source position. */

struct Rot1232B8 {
    float m[12];
};

struct Mat1232B8 {
    struct Rot1232B8 r;
    float p[3];
};

void func_129388(float *q, struct Mat1232B8 *m);
void func_129058(float *out, float *a, float *b, float t);
void func_129220(struct Mat1232B8 *m, float *q);

static __inline__ void vcopy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_129598(struct Mat1232B8 *dst, struct Mat1232B8 *src, struct Mat1232B8 *other, float t)
{
    float pos[3];
    float qa[4];
    float qb[4];
    float qc[4];

    vcopy(pos, src->p);
    if (t < 1.0f) {
        func_129388(qa, src);
        func_129388(qb, other);
        func_129058(qc, qa, qb, t);
        func_129220(dst, qc);
    } else {
        dst->r = other->r;
    }
    vcopy(dst->p, pos);
}
