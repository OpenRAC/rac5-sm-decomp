/* RAC5 role
 * Symbol: func_1EE248
 * Name: SludgeArmor_SpawnFlung
 * Kind: descriptive
 * Subsystem: Player armor / Sludge effect
 * Confidence: medium
 * Behavior: Starts one flung piece of the sludge effect at a point. It fills
 *   a burst record with the point, a radius of 0.1, two factors of 0.2 and one
 *   of two settings chosen by the flag, and emits one particle from it.
 * Evidence: func_1F9F88 emits particles around the point of a burst record,
 *   and D_00222B80 and D_00222B7C are the two particle groups. The same
 *   function in OpenRAC/rac-sac-decomp is named SludgeArmor_SpawnFlung, with a
 *   point and a bool.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1EE248; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1EE248 */
struct Rec1D7260 {
    float v[3];
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    char *p_1C;
};

extern int D_00222B80;
extern int D_00222B7C;
extern char D_002451F0[];
extern char D_002451C8[];
void func_1F9F88(int a, int b, struct Rec1D7260 *c, int d, float e, float f);

void func_1EE248(float *src, int flag)
{
    struct Rec1D7260 r;
    float k;
    float z;

    r.v[0] = src[0];
    r.v[1] = src[1];
    r.v[2] = src[2];
    if (flag != 0) {
        r.p_1C = D_002451F0;
    } else {
        r.p_1C = D_002451C8;
    }
    r.f_18 = 0.0f;
    k = 0.2f;
    r.f_0C = 0.1f;
    r.f_10 = k;
    r.f_14 = k;
    z = r.f_18;
    func_1F9F88(D_00222B80, D_00222B7C, &r, 1, z, z);
}
