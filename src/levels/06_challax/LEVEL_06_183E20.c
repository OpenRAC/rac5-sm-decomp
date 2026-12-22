/* RAC5 role
 * Symbol: func_183E20
 * Name: SpawnTrackedObject
 * Kind: inferred
 * Subsystem: Objects / Creation
 * Confidence: medium
 * Behavior: Finds the object definition with the id 0x7E9AAB1D in the level
 *   data and creates an object from it. When that succeeds it stores two
 *   arguments and the distance between the object and a given point in the
 *   state of the object. Returns the object or null.
 * Evidence: func_076150 creates an object from a definition and its result
 *   is used as an object with a position and a state pointer. sqrtf gives the
 *   distance. The class of the definition and the meaning of the two stored
 *   values are not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x183E20; one complete USA placement
 */

/* LEVEL_06.REL:0x183E20 */
typedef struct {
    char pad_00[0x24];
    unsigned int id_24;
    char pad_28[0x1C];
} Definition;

typedef struct {
    char pad_00[0x34];
    Definition *definitions_34;
    unsigned int count_38;
} LevelData;

typedef struct {
    int f_00;
    float distance_04;
    int f_08;
} State;

typedef struct {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x18];
    State *state_54;
} Obj;

extern LevelData *D_001F5990;
extern float sqrtf(float x);
extern Obj *func_076150(Definition *definition, unsigned int key, int a, int flags);

static __inline__ void Sub3(float *d, const float *a, const float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ Definition *FindDefinition(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001F5990->count_38; i++) {
        if (D_001F5990->definitions_34[i].id_24 == id) {
            return &D_001F5990->definitions_34[i];
        }
    }
    return 0;
}

Obj *func_183E20(int transform, int first, int second, const float *point)
{
    Definition *definition;
    Obj *o;
    State *state;
    float delta[3];

    definition = FindDefinition(0x7E9AAB1D);
    if (definition == 0) {
        o = 0;
    } else {
        o = func_076150(definition, 0, transform, 0xFF);
    }
    if (o != 0) {
        state = o->state_54;
        state->f_00 = first;
        Sub3(delta, o->pos, point);
        state->distance_04 = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        state->f_08 = second;
    }
    return o;
}
