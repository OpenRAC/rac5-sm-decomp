/* RAC5 role
 * Symbol: f
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_0F1988. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_0F1988 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0F1948; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0F1948 */
extern int D_001B48B8;

extern int func_0F1988(void *a, int b, int c, int d, float e);

int f(int p0, int p1, int p2)
{
    int *v1 = (int *)D_001B48B8;
    char buf[8];

    return func_0F1988(p2 ? (void *)p2 : (void *)buf, p0, v1[2], p1,
                *(float *)(p1 + 0xC));
}
