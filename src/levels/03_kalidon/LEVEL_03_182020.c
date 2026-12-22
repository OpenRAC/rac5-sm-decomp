/* RAC5 role
 * Symbol: func_182020
 * Name: RebuildRingMeshes
 * Kind: descriptive
 * Subsystem: Rendering / Procedural meshes
 * Confidence: medium
 * Behavior: For each of two meshes it computes the vertex count from the
 *   ring and segment numbers in D_002204F8, stores it and passes the vertex
 *   buffer with the ring parameters to func_09E680. Then, for each of four
 *   models, it replaces bits 16 to 26 of every record word with the palette
 *   value that D_002B2C40 holds for the record index and refreshes the model
 *   state with func_1FE528.
 * Evidence: The count formula uses the ring and segment fields that are also
 *   passed to func_09E680, and the records have a stride of 0x38 with the
 *   index at 0x30 and the packed word at 0x34. That the 11 replaced bits
 *   select a palette or texture is inferred from their use as an index table
 *   value.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x182020; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x182020 */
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

extern Ring D_002204F8[];
extern Mesh D_003B1A14[];
extern Model D_003B0EA8[];
extern int D_002B2C40[];

extern void func_09E680(int vertices, int count, int rings, int segments, int flags, float inner, float outer, float height);
extern void func_1FE528(State *state, unsigned int bits);

void func_182020(void)
{
    int i;
    int j;
    int n;
    int k;

    for (i = 0; i != 2; i++) {
        Ring *p = &D_002204F8[i];
        Mesh *e = &D_003B1A14[i];

        e->count = (2 * (p->segments + 1) + 1) * (p->rings - 1) - 1;
        func_09E680(e->vertices, e->count, p->rings, p->segments, 0, p->inner, p->outer, p->height);
    }
    for (k = 0; k != 4; k = n) {
        Model *s = &D_003B0EA8[k];
        int count = s->count;

        n = k + 1;
        for (j = 0; j != count; j++) {
            Rec *r = &s->recs[j];

            r->bits = (r->bits & 0xF800FFFF) | (D_002B2C40[r->index] << 16);
        }
        func_1FE528(&s->state, (D_002B2C40[179] << 16) | 0xB8001059);
    }
}
