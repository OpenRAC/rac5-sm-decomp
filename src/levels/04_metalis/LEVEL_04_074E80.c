/* RAC5 role
 * Symbol: func_074E80
 * Name: CreateChainSegment
 * Kind: descriptive
 * Subsystem: Particles / Creation
 * Confidence: medium
 * Behavior: Creates the pair of particles of one segment. The first gets a
 *   random texture, the first size and color of the settings, the start point,
 *   and the data that func_0755A8 needs to compute its end point. The second
 *   gets another random texture, the second size and color and the same two
 *   points. Both store five times the length as a byte and the first keeps a
 *   link to the second. Then it creates the number of child particles given by
 *   the settings and chains them, each one starting from the one before.
 *   Returns the first particle, or 0 when a particle could not be created.
 * Evidence: func_096CC0 and func_096BA8 return particle records for a layer,
 *   a blend mode and a texture, func_075198 is the accepted creation of one
 *   child, func_09A948 releases a particle unless it is the one kept in
 *   D_0020F858. LEVEL_04:074878 calls the body with a rate that grows from
 *   segment to segment. Which effect the chain belongs to is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x074E80; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x074E80 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Part Part;

typedef struct Link {
    const Vec3 *from;
    Part *partner;
    float rate;
    const Vec3 *dir;
    Part *firstChild;
    Part *lastChild;
    Part *next;
    float *base;
} Link;

struct Part {
    void (*update)(void);
    char pad_04[3];
    unsigned char length;
    int color;
    Vec3 pos;
    float size;
    int endColor;
    Vec3 end;
    float endSize;
    union {
        Link link;
        struct {
            char pad_00[0xC];
            Part *next;
        } child;
    } data;
};

typedef struct Def {
    int firstColor;
    int secondColor;
    float firstSize;
    float secondSize;
    char pad_10[0x28];
    unsigned int children;
    char pad_3C[0xC];
    int *textures;
    int textureCount;
} Def;

typedef struct Texture {
    unsigned short id;
    unsigned short pad;
} Texture;

extern Texture D_002B25C0[];
extern Part *D_0020F858;

extern int rand(void);
extern float sqrtf(float x);
extern Part *func_075198(void *owner, Def *def, Part *source);
extern void func_0755A8(void *owner, Def *def, Part *part);
extern void *func_096BA8(int layer, int blend, unsigned int texture, int kind, int unused);
extern void *func_096CC0(int layer, int blend, unsigned int texture, int kind, int unused);
extern void func_09A948(Part *part);

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomTexture(const Def *def)
{
    int index = RandomIndex(def->textureCount);

    return def->textures[index];
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    float d = x * x + y * y + z * z;

    return sqrtf(d);
}

static __inline__ void Remove(Part *part)
{
    if (part == 0)
        return;
    if (part == D_0020F858)
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 4 of 198 words differ */ D_0020F858 = 0; } while (0);
    else
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 41 of 198 words differ */ func_09A948(part); } while (0);
}

Part *func_074E80(void *owner, Def *def, const Vec3 *from, const Vec3 *dir, float rate, float *base)
{
    Part *first;
    Part *second;
    Part *source;
    int texture;
    Link *link;
    unsigned int i;

    texture = RandomTexture(def);
    first = func_096CC0(0, 1, D_002B25C0[texture].id, 1, 1);
    if (first == 0)
        return 0;
    first->size = first->endSize = def->firstSize;
    first->endColor = first->color = def->firstColor;
    first->update = 0;
    Copy(&first->pos, from);
    link = &first->data.link;
    link->from = from;
    link->base = base;
    link->rate = rate;
    link->dir = dir;
    link->next = 0;
    link->lastChild = 0;
    link->firstChild = 0;
    func_0755A8(owner, def, first);
    texture = RandomTexture(def);
    second = func_096BA8(0, 1, D_002B25C0[texture].id, 1, 1);
    if (second == 0) {
        Remove(first);
        return second;
    }
    second->size = second->endSize = def->secondSize;
    second->endColor = second->color = def->secondColor;
    second->update = 0;
    Copy(&second->pos, from);
    Copy(&second->end, &first->end);
    second->length = first->length = (int)(Distance(&first->end, &first->pos) * 5.0f);
    second->data.link.partner = 0;
    link->partner = second;
    source = first;
    for (i = 0; i < def->children; i++) {
        Part *child = func_075198(owner, def, source);

        if (i == 0)
            link->firstChild = child;
        if (link->lastChild != 0)
            link->lastChild->data.child.next = child;
        link->lastChild = child;
        source = child;
    }
    return first;
}
