/* RAC5 role
 * Symbol: func_1214D0
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_121510. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_121510 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1214D0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1214D0 */
typedef struct {
    char pad0[8];
    int f_08;
} G;

extern G *D_0024FC68;

int func_121510(void *a0, void *a1, int a2, void *a3, float f);

int func_1214D0(void *a0, void *a1, char *a2)
{
    char buf[8];
    void *p = a2 ? (void *)a2 : (void *)buf;

    return func_121510(p, a0, D_0024FC68->f_08, a1, *(float *)((char *)a1 + 0xC));
}
