/* RAC5 role
 * Symbol: func_10EEA0
 * Name: SphereTouchesFace
 * Kind: descriptive
 * Subsystem: Collision / Level faces
 * Confidence: high
 * Behavior: Tests whether a sphere touches one face of the level collision.
 *   Takes the vertex table of the loaded collision data and the radius of the
 *   sphere and passes them to func_10EEE0. Uses a local buffer when the caller
 *   gives no place for the contact point. Returns 1 when the sphere touches
 *   the face, otherwise 0.
 * Evidence: func_10EEE0 finds the point of a triangle nearest to a sphere
 *   and returns whether it lies inside the sphere. The caller that pushes a
 *   sphere out of the level walks the faces of the grid cells and tests the
 *   result.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x10EEA0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x10EEA0 */
typedef struct {
    char pad[0x0C];
    float angle;
} Body;

typedef struct {
    char  pad[0x08];
    void *f8;
} Node;

typedef struct {
    Node *p;
} Holder;

extern Holder D_00220000[];

extern int func_10EEE0(void *, int, void *, Body *, float);

int func_10EEA0(int a, Body *b, void *c)
{
    char buf[16];
    Node *n = D_00220000[-0x2F6].p;

    return func_10EEE0(c ? c : buf, a, n->f8, b, b->angle);
}
