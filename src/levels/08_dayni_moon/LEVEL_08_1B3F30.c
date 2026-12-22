/* RAC5 role
 * Symbol: func_1B3F30
 * Name: AdvanceSpiralInsideRing
 * Kind: descriptive
 * Subsystem: Vector math / Spiral motion
 * Confidence: medium
 * Behavior: Advances a stored spiral by a number of steps and writes the new
 *   planar point. When the point is more than 9 units from the fixed centre,
 *   pulls it back onto the 9-unit circle.
 * Evidence: func_02B1F8 accumulates a clamped radius and angle over the
 *   given steps. The step count is a global divided by the result of
 *   func_0274E8. The squared distance is compared with 81. The object that
 *   follows the point is not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B3F30; one complete USA placement
 */

/* LEVEL_08.REL:0x1B3F30 */
typedef struct Level {
    float x;
    float y;
    float z;
} Level;

extern Level D_0026F558;
extern float D_0026F9B8;
extern char D_002843D0[];
extern char D_00284298[];
extern float sqrtf(float x);
extern float func_0274E8(void);
extern unsigned int func_233E00(float v);
extern void func_02B1F8(float *s, float *out, unsigned int n, float *b);

static __inline__ char *Sound(char *bank)
{
    return bank + 0xB3C;
}

void func_1B3F30(float *pos)
{
    float d[2];
    float len;
    float inv;
    Level *c;
    unsigned int n;

    c = &D_0026F558;
    n = func_233E00(D_0026F9B8 / func_0274E8());
    func_02B1F8((float *)Sound(D_002843D0), pos, n, (float *)D_00284298);
    d[0] = pos[0] - D_0026F558.x;
    d[1] = pos[1] - c->z;
    len = d[0] * d[0] + d[1] * d[1];
    if (81.0f < len) {
        inv = 9.0f / sqrtf(len);
        d[0] = d[0] * inv;
        d[1] = d[1] * inv;
        pos[0] = d[0] + D_0026F558.x;
        pos[1] = d[1] + c->z;
    }
}
