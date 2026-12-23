/* RAC5 role
 * Symbol: func_079440
 * Name: UpdateBeamGeometry
 * Kind: descriptive
 * Subsystem: Effects / Beam geometry
 * Confidence: medium
 * Behavior: Updates a beam between two moving points. It places the middle
 *   point halfway between them, moves it along the axis by the offset of the
 *   settings, and stores the vectors from the start to the middle and from the
 *   middle to the end. It then walks the chain of nodes, updates each one, and
 *   on a random frame, once per configured period on average, first gives
 *   every node a new drift.
 * Evidence: The layout is the one that LEVEL_04:0x0741E0 of the same module
 *   sets up. func_079210 initialises the motion of a node and func_0786E0
 *   updates one node of the chain. The caller LEVEL_04:0x0744E0 runs it in
 *   every active state of the beam. The computed length of the beam is not
 *   used.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x079440; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x079440 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Node {
    char pad00[0x48];
    struct Node *next;
} Node;

typedef struct {
    Vec3 to_middle;
    Vec3 *start;
    Vec3 from_middle;
    Vec3 *end;
    Vec3 *direction;
    char pad24[0xC];
    Vec3 middle;
    Node *nodes;
    char pad40[0xA];
    unsigned char node_count;
} Beam;

typedef struct {
    char pad00[0x20];
    float offset;
    char pad24[0x34];
    int drift_period;
} BeamDef;

extern float sqrtf(float x);
extern int rand(void);

extern void func_079210(Beam *beam, BeamDef *def, Node *node);
extern void func_0786E0(Beam *beam, BeamDef *def, Node *node);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void func_079440(Beam *beam, BeamDef *def)
{
    Vec3 delta;
    Node *node;
    unsigned int i;
    int drift;

    Sub(&delta, beam->end, beam->start);
    Length(&delta);
    Scale(&beam->middle, &delta, 0.5f);
    Add(&beam->middle, beam->start);
    AddScaled(&beam->middle, beam->direction, def->offset);
    Sub(&beam->to_middle, &beam->middle, beam->start);
    Sub(&beam->from_middle, beam->end, &beam->middle);
    drift = RandomInt(def->drift_period) < 1;
    node = beam->nodes;
    for (i = 0; i < beam->node_count && node != 0; i++) {
        if (drift)
            func_079210(beam, def, node);
        func_0786E0(beam, def, node);
        node = node->next;
    }
}
