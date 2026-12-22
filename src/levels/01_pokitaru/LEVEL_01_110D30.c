/* RAC5 role
 * Symbol: func_110D30
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_110D70. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_110D70 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x110D30; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x110D30 */
typedef struct {
    int f_00;
    int f_04;
    int f_08;
} Rec;

typedef struct {
    char pad[0xC];
    float f_0C;
} Obj;

extern Rec *D_00206DA8;

extern int func_110D70(void *a0, int a1, int a2, Obj *a3, float f);

int func_110D30(int a0, Obj *a1, int *a2)
{
    int buf[4];
    int *p;

    p = a2 ? a2 : buf;
    return func_110D70(p, a0, D_00206DA8->f_08, a1, a1->f_0C);
}
