/* RAC5 role
 * Symbol: func_1A4188
 * Name: RebuildRingMeshes
 * Kind: descriptive
 * Subsystem: Rendering / Procedural meshes
 * Confidence: medium
 * Behavior: For each of two meshes it computes the vertex count from the
 *   ring and segment numbers in D_00251090, stores it and passes the vertex
 *   buffer with the ring parameters to func_0A91F8. Then, for each of four
 *   models, it replaces bits 16 to 26 of every record word with the palette
 *   value that D_002E7040 holds for the record index and refreshes the model
 *   state with func_22AD40.
 * Evidence: The count formula uses the ring and segment fields that are also
 *   passed to func_0A91F8, and the records have a stride of 0x38 with the
 *   index at 0x30 and the packed word at 0x34. That the 11 replaced bits
 *   select a palette or texture is inferred from their use as an index table
 *   value.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1A4188; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1A4188 */
typedef struct Ring {
    int rings;
    int segments;
    float inner;
    float outer;
    float height;
} Ring;

typedef struct Mesh {
    int vertices;
    int count;
    int pad08;
} Mesh;

typedef struct Rec {
    char pad00[0x30];
    int index;
    unsigned int bits;
} Rec;

typedef struct State {
    float scale;
    char pad04[4];
    unsigned int packed;
    float inverse;
    unsigned int mask;
    float fraction;
} State;

typedef struct Model {
    char pad000[0x228];
    Rec *recs;
    int count;
    State state;
    char pad248[8];
} Model;

extern Ring D_00251090[];
extern Mesh D_003E7A64[];
extern Model D_003E6EF8[];
extern int D_002E7040[];

extern void func_0A91F8(int vertices, int count, int rings, int segments, int flags, float inner, float outer, float height);
extern void func_22AD40(State *state, unsigned int bits);

void func_1A4188(void)
{
    int i;
    int j;
    int n;
    int k;

    for (i = 0; i != 2; i++) {
        Ring *p = &D_00251090[i];
        Mesh *e = &D_003E7A64[i];

        e->count = (2 * (p->segments + 1) + 1) * (p->rings - 1) - 1;
        func_0A91F8(e->vertices, e->count, p->rings, p->segments, 0, p->inner, p->outer, p->height);
    }
    for (k = 0; k != 4; k = n) {
        Model *s = &D_003E6EF8[k];
        int count = s->count;

        n = k + 1;
        for (j = 0; j != count; j++) {
            Rec *r = &s->recs[j];

            r->bits = (r->bits & 0xF800FFFF) | (D_002E7040[r->index] << 16);
        }
        func_22AD40(&s->state, (D_002E7040[179] << 16) | 0xB8001059);
    }
}
