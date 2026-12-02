/* USA LEVEL_03.REL:189F70. Initializes a controller and associates path followers with configured objects.
 * Measured with gnu-ee-trial-divpad-blockmove and gnu-ee-trial.
 * LEVEL_03.REL:189F70: 736/784 linked bytes,
 * 190 differing words, first difference +0x8.
 * Reopen when the following can be tested. Confirm the path and query
 * structures in the paired cleanup and retry construction as the observed
 * aggregate.
 */

typedef struct {
    float x, y, z;
} Vec3;

struct PathPoint {
    Vec3 pos;
    float w;
};

struct Path {
    char pad00[4];
    struct PathPoint *points;
    char pad08[0xc];
    unsigned short count;
};

struct PathFollower {
    float speed;
    Vec3 target;
    union {
        unsigned int offset;
        struct Path *path;
    } resource;
    char pad14[4];
    unsigned char current;
    unsigned char next;
};

struct BodyProperties {
    char pad00[0xc];
    int word0c, word10, word14;
    char pad18[0x1c];
};

struct Class {
    char pad00[4];
    struct BodyProperties *properties;
    char pad08[0x37];
    unsigned char flag3f;
};

struct Obj;

struct Node {
    struct Node *next;
    char pad04[0xa];
    unsigned char type;
    unsigned char row;
    struct Obj *owner;
    struct Node *prev;
};

struct Obj {
    char pad00[0x30];
    Vec3 position;
    char pad3c[4];
    struct Class *type;
    unsigned char propertyIndex;
    char pad45[0xf];
    struct PathFollower *follower;
    struct Node *node;
    char pad5c[8];
    unsigned int flags;
    char pad68[0xe];
    unsigned char distanceA, distanceB;
};

struct List {
    char pad00[0x68];
};

extern char *D_0021F414;
extern struct List D_0024A578[];
extern float sqrtf(float x);
extern int func_081B70(void *, void *, void *);
extern void func_0951A0(struct List *, struct Node *, Vec3 *, Vec3 *, unsigned int);

int func_189F70(struct Obj *o)
{
    struct PathFollower *f = o->follower;
    struct Node *node = o->node;
    struct PathPoint *point;
    struct BodyProperties *p;
    Vec3 nearPoint, farPoint;
    float length;
    unsigned int flags;
    int row;

    if (f->resource.offset == 0)
        return 0;
    f->resource.path = (struct Path *)(D_0021F414 + f->resource.offset);
    point = &f->resource.path->points[f->current];
    o->position.x = point->pos.x;
    o->position.y = point->pos.y;
    o->position.z = point->pos.z;
    f->next = f->current + 1;
    if (f->resource.path->count <= f->current)
        f->next = 0;
    point = &f->resource.path->points[f->next];
    f->target.x = point->pos.x - o->position.x;
    f->target.y = point->pos.y - o->position.y;
    f->target.z = point->pos.z - o->position.z;
    length = f->target.x * f->target.x + f->target.y * f->target.y + f->target.z * f->target.z;
    if (!(length < 2.384185791015625e-7f)) {
        float inv = 1.0f / sqrtf(length);
        f->target.x *= inv;
        f->target.y *= inv;
        f->target.z *= inv;
    }
    f->target.x += o->position.x;
    f->target.y += o->position.y;
    f->target.z += o->position.z;
    f->speed *= 0.033333335f;
    o->distanceB = 0x28;
    o->distanceA = 0x40;
    node->type = 2;
    node->owner = o;
    node->prev = 0;
    node->next = 0;

    flags = (o->flags & 0x1420) | 1;
    p = &o->type->properties[o->propertyIndex];
    if (p->word0c)
        flags |= 0x80;
    if (p->word10)
        flags |= 0x100;
    if (p->word14)
        flags |= 0x200;
    if (o->type->flag3f == 1)
        flags |= 0x800;
    if (o->flags & 8)
        flags |= 0x400;
    if (func_081B70(&nearPoint, &farPoint, o)) {
        row = 8.0f < farPoint.x - nearPoint.x || 8.0f < farPoint.z - nearPoint.z;
        node->row = row;
        func_0951A0(&D_0024A578[row], node, &nearPoint, &farPoint, flags);
    }
    o->flags |= 0x20000;
    return 1;
}
