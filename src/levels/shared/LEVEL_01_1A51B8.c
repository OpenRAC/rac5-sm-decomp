/* RAC5 role
 * Symbol: func_1A51B8
 * Name: RescaleBasisToLengthTwo
 * Kind: descriptive
 * Subsystem: Vector math / Basis
 * Confidence: high
 * Behavior: Rescales the third, first and second axis vectors of a matrix to
 *   length 2. An axis whose squared length is below 2.38e-07 is left
 *   unchanged. Returns nothing.
 * Evidence: The code computes 2.0 divided by the square root of each squared
 *   length and multiplies the three components by it. Why the length is 2
 *   instead of 1 is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1A51B8, LEVEL_02.REL + 0x1C49F8,
 *   LEVEL_03.REL + 0x1B82C0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1A51B8 */
typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct Basis {
    V3 a;
    float pad0C;
    V3 b;
    float pad1C;
    V3 c;
} Basis;

extern float sqrtf(float x);

static __inline__ void Renorm(V3 *v)
{
    float two = 2.0f;
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    float s;

    if (len < 2.3841858e-07f) {
        return;
    }
    s = two / sqrtf(len);
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

void func_1A51B8(Basis *m)
{
    Renorm(&m->c);
    Renorm(&m->a);
    Renorm(&m->b);
}
