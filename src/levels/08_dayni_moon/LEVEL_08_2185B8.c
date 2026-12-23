/* RAC5 role
 * Symbol: func_2185B8
 * Name: SludgeArmor_SpawnFlung
 * Kind: descriptive
 * Subsystem: Player armor / Sludge effect
 * Confidence: medium
 * Behavior: Starts one flung piece of the sludge effect at a point. It fills
 *   a burst record with the point, a radius of 0.1, two factors of 0.2 and one
 *   of two settings chosen by the flag, and emits one particle from it.
 * Evidence: func_225590 emits particles around the point of a burst record,
 *   and D_00252D88 and D_00252D84 are the two particle groups. The same
 *   function in OpenRAC/rac-sac-decomp is named SludgeArmor_SpawnFlung, with a
 *   point and a bool.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2185B8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x2185B8 */
struct Rec1D7260 {
    float v[3];
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    char *p_1C;
};

extern int D_00252D88;
extern int D_00252D84;
extern char D_00279990[];
extern char D_00279968[];
void func_225590(int a, int b, struct Rec1D7260 *c, int d, float e, float f);

void func_2185B8(float *src, int flag)
{
    struct Rec1D7260 r;
    float k;
    float z;

    r.v[0] = src[0];
    r.v[1] = src[1];
    r.v[2] = src[2];
    if (flag != 0) {
        r.p_1C = D_00279990;
    } else {
        r.p_1C = D_00279968;
    }
    r.f_18 = 0.0f;
    k = 0.2f;
    r.f_0C = 0.1f;
    r.f_10 = k;
    r.f_14 = k;
    z = r.f_18;
    func_225590(D_00252D88, D_00252D84, &r, 1, z, z);
}
