/* RAC5 role
 * Symbol: func_107D30
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_107D70. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_107D70 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x107D30; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x107D30 */
typedef struct {
    int p00;
    int p04;
    int f08;
} Ctx;

extern Ctx *D_001D7A28;
extern int func_107D70(void *a0, void *a1, int a2, void *a3, float v);

int func_107D30(void *a0, float *a1, void *a2)
{
    char buf[0x10];
    void *p = a2 ? a2 : (void *)buf;

    return func_107D70(p, a0, D_001D7A28->f08, a1, a1[3]);
}
