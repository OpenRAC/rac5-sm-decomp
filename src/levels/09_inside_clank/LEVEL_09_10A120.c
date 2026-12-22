/* RAC5 role
 * Symbol: func_10A120
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_10A160. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_10A160 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x10A120; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x10A120 */
typedef struct {
    char pad0[0x8];
    int f_8;
} Hdr;

extern Hdr *D_001F08A8;

int func_10A160(int a0, int a1, int a2, int a3, float f);

int func_10A120(int a0, int a1, int a2)
{
    int buf;

    return func_10A160(a2 ? a2 : (int)&buf, a0, D_001F08A8->f_8, a1,
                *(float *)(a1 + 0xC));
}
