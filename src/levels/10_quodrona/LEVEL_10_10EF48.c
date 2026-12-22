/* RAC5 role
 * Symbol: func_10EF48
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_10EF88. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_10EF88 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x10EF48; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x10EF48 */
typedef struct {
    int f00;
    int f04;
    int f08;
} H;

extern H *D_0020FA08;

int func_10EF88(int a0, int a1, int a2, int a3, float f12);

int func_10EF48(int a0, int a1, int *a2)
{
    int local;
    H *h = D_0020FA08;

    return func_10EF88(a2 ? a2 : &local, a0, h->f08, a1, *(float *)(a1 + 0xC));
}
