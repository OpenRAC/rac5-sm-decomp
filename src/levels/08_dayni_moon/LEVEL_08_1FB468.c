/* RAC5 role
 * Symbol: func_1FB468
 * Name: CollideWithAttachedShapes
 * Kind: descriptive
 * Subsystem: Collision / Body against shapes
 * Confidence: high
 * Behavior: Tests body idx of the table, as a circle with the radius of its
 *   contact record, against every enabled shape attached to the world. For the
 *   first shape it overlaps, it calls the hit callback of the shape with the
 *   contact point when there is one, resolves the contact through func_1FB618
 *   with the callback result (1 without a callback) and returns 1. It returns
 *   0 when no shape is touched.
 * Evidence: func_12EDB8 pushes a circle out of an oriented box and reports
 *   the contact normal, and func_1FB618 pushes the body away and plays the hit
 *   sound. The box is the node matrix unless the shape supplies one through
 *   its own callback.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1FB468; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1FB468 */
typedef struct Node Node;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Box;

typedef struct {
    void *pad00;
    int (*hit)(Node *node, void *entry, void *contact, Vec2 *dir, Vec2 *at);
    void *pad08;
    void (*matrix)(Node *node, Box *out);
    float extent[4];
} ShapeOps;

typedef struct {
    ShapeOps *ops;
    unsigned char on;
} Shape;

struct Node {
    char pad00[0x58];
    Shape *shape;
};

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Body;

typedef struct {
    Body *body;
    int pad04;
} Entry;

typedef struct {
    Entry entries[8];
    char pad40[7];
    unsigned char count;
} Table;

typedef struct {
    char pad00[0x54];
    Node **nodes;
    Table *table;
} World;

typedef struct {
    char pad00[0x14];
    float radius;
} Contact;

extern int func_12EDB8(float *px, float *pz, float *out, Box *m, float r, float *he);
extern void func_1FB618(World *w, Contact *contacts, int idx, Vec2 *dir, int play);

int func_1FB468(World *w, Contact *contacts, int idx)
{
    Vec2 dir;
    Box box;
    Vec2 at;
    Table *table;
    Node **nodes;
    Body *body;
    Node *node;
    Vec3 *pos;
    ShapeOps *ops;
    Box *m;
    float r;
    unsigned int i;
    int play;

    table = w->table;
    nodes = w->nodes;
    body = table->entries[idx].body;
    r = contacts[idx].radius;
    for (i = 0; i < table->count; i++) {
        node = nodes[i];
        if ((node->shape->on ^ 1) & 1)
            continue;
        ops = node->shape->ops;
        m = (Box *)node;
        if (ops->matrix != 0) {
            m = &box;
            ops->matrix(node, m);
        }
        pos = &body->pos;
        if ((unsigned char)func_12EDB8(&pos->x, &pos->z, (float *)&dir, m, r, ops->extent)) {
            play = 1;
            if (ops->hit != 0) {
                at.x = pos->x + dir.x * -r;
                at.z = pos->z + dir.z * -r;
                play = ops->hit(node, &table->entries[idx], &contacts[idx], &dir, &at);
            }
            func_1FB618(w, contacts, idx, &dir, play);
            return 1;
        }
    }
    return 0;
}
