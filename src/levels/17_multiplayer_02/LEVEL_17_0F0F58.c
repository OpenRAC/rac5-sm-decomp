/* RAC5 role
 * Symbol: func_0F0F58
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_0F0F98. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_0F0F98 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0F0F58; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0F0F58 */
extern int D_001A7EB8;
extern int func_0F0F98(void *a0, void *a1, int a2, void *a3, float f12);

int func_0F0F58(char *a0, char *a1, char *a2)
{
    char buf[0x10];

    return func_0F0F98(a2 != 0 ? a2 : buf, a0, *(int *)(D_001A7EB8 + 8), a1,
                *(float *)(a1 + 0xC));
}
