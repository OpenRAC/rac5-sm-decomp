/* RAC5 role
 * Symbol: func_1D99C0
 * Name: InitSegmentTables
 * Kind: descriptive
 * Subsystem: Static initialization / Segment chain
 * Confidence: high
 * Behavior: Runs only for initialization at the default priority 0xFFFF. It
 *   sets the record D_00398C68 to (0, 0, 0, 1) and fills D_00398C78 with the
 *   reciprocals of the seven segment widths in D_0022AD68.
 * Evidence: The caller right behind it passes 1 and 0xFFFF, the usual
 *   arguments of a compiler-generated static initializer. A drawing function
 *   of the same chain reads the segment widths from D_0022AD68. Where the
 *   reciprocals are read is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1D99C0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1D99C0 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern const float D_0022AD68[7];
extern Vec4 D_00398C68;
extern float D_00398C78[7];

static __inline__ void SetIdentity(Vec4 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    v->w = 1.0f;
}

/* The table is one initializer list in the original object. */
#define SET_INVERSES(out, in) \
    { \
        float *p = (out); \
        *p++ = 1.0f / (in)[0]; \
        *p++ = 1.0f / (in)[1]; \
        *p++ = 1.0f / (in)[2]; \
        *p++ = 1.0f / (in)[3]; \
        *p++ = 1.0f / (in)[4]; \
        *p++ = 1.0f / (in)[5]; \
        *p++ = 1.0f / (in)[6]; \
    }

void func_1D99C0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        SetIdentity(&D_00398C68);
        SET_INVERSES(D_00398C78, D_0022AD68);
    }
}
