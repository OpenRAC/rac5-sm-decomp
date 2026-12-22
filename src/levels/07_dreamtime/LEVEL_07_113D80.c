/* RAC5 role
 * Symbol: func_113D80
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_113DC0. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_113DC0 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x113D80; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x113D80 */
typedef struct {
    int w_00;
    int w_04;
    int w_08;
} Ctx;

extern Ctx *D_0021B0A8;

extern int func_113DC0(void *a0, void *a1, int a2, void *a3, float f1);

int func_113D80(void *a0, void *a1, void *a2)
{
    char local[16];
    Ctx *ctx = D_0021B0A8;

    return func_113DC0(a2 != 0 ? a2 : local, a0, ctx->w_08, a1,
                *(float *)((char *)a1 + 0xC));
}
