/* RAC5 role
 * Symbol: func_166940
 * Name: RebuildRingMeshes
 * Kind: descriptive
 * Subsystem: Rendering / Procedural meshes
 * Confidence: medium
 * Behavior: For each of two meshes it computes the vertex count from the
 *   ring and segment numbers in D_001D8BA8, stores it and passes the vertex
 *   buffer with the ring parameters to func_098178. Then, for each of four
 *   models, it replaces bits 16 to 26 of every record word with the palette
 *   value that D_00263C80 holds for the record index and refreshes the model
 *   state with func_1B6B70.
 * Evidence: The count formula uses the ring and segment fields that are also
 *   passed to func_098178, and the records have a stride of 0x38 with the
 *   index at 0x30 and the packed word at 0x34. That the 11 replaced bits
 *   select a palette or texture is inferred from their use as an index table
 *   value.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x166940; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x166940 */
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

extern Ring D_001D8BA8[];
extern Mesh D_00360B34[];
extern Model D_0035FFC8[];
extern int D_00263C80[];

extern void func_098178(int vertices, int count, int rings, int segments, int flags, float inner, float outer, float height);
extern void func_1B6B70(State *state, unsigned int bits);

void func_166940(void)
{
    int i;
    int j;
    int n;
    int k;

    for (i = 0; i != 2; i++) {
        Ring *p = &D_001D8BA8[i];
        Mesh *e = &D_00360B34[i];

        e->count = (2 * (p->segments + 1) + 1) * (p->rings - 1) - 1;
        func_098178(e->vertices, e->count, p->rings, p->segments, 0, p->inner, p->outer, p->height);
    }
    for (k = 0; k != 4; k = n) {
        Model *s = &D_0035FFC8[k];
        int count = s->count;

        n = k + 1;
        for (j = 0; j != count; j++) {
            Rec *r = &s->recs[j];

            r->bits = (r->bits & 0xF800FFFF) | (D_00263C80[r->index] << 16);
        }
        func_1B6B70(&s->state, (D_00263C80[179] << 16) | 0xB8001059);
    }
}
