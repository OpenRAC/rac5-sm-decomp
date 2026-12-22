/* RAC5 role
 * Symbol: func_0F0180
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_0F01C0. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_0F01C0 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0F0180; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0F0180 */
typedef struct {
    int i_00;
    int i_04;
    int i_08;
    float f_0C;
} Obj;

typedef struct {
    Obj *p;
} Holder;

extern Holder D_001B5D38;

extern int func_0F01C0(void *a0, int a1, int a2, Obj *a3, float f12);

int func_0F0180(int a0, Obj *a1, int a2)
{
    char buf[0x10];
    void *p = a2 ? (void *)a2 : (void *)buf;

    return func_0F01C0(p, a0, D_001B5D38.p->i_08, a1, a1->f_0C);
}
