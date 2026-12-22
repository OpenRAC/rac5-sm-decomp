/* RAC5 role
 * Symbol: func_103558
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_103598. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_103598 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x103558; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x103558 */
typedef struct {
    char pad[8];
    int f08;
} H;

extern H *D_001DA1A8;

extern int func_103598(void *a0, int a1, int a2, void *a3, float a4);

int func_103558(int a0, int a1, int a2)
{
    char buf[16];

    return func_103598(a2 ? (void *)a2 : (void *)buf, a0, D_001DA1A8->f08, (void *)a1,
                *(float *)(a1 + 0xC));
}
