/* USA LEVEL_08.REL 0x1B3F30, 292-byte candidate.
 * gnu-ee-trial-divpad/gnu-ee-trial at -O2 -G0 linked 288 bytes with
 * 52 differing words, first at +0x48. The named import site is displaced.
 * Reopen when the original two-step field address can be preserved through compilation and the named sqrtf site remains at +0xBC.
 */
typedef struct {
    float x, z;
} Point2;

extern float D_0026F9B8;
extern float D_0026F558[3];
typedef struct {
    char pad00[0xB3C];
    float path[11];
} PathOwner;

extern PathOwner D_002843D0;
extern float D_00284298[];
extern float func_0274E8(void);
extern float sqrtf(float value);
extern unsigned int func_233E00(float value);
extern void func_02B1F8(float *path, float *point, unsigned int i, float *limits);

void func_1B3F30(Point2 *point)
{
    float *center = D_0026F558;
    unsigned int frame = func_233E00(D_0026F9B8 / func_0274E8());
    Point2 d;
    float len2;

    func_02B1F8(D_002843D0.path, &point->x, frame, D_00284298);
    d.x = point->x - D_0026F558[0];
    d.z = point->z - center[2];
    len2 = d.x * d.x + d.z * d.z;
    if (81.0f < len2) {
        float scale = 9.0f / sqrtf(len2);
        d.x *= scale;
        d.z *= scale;
        point->x = d.x + D_0026F558[0];
        point->z = d.z + center[2];
    }
}
