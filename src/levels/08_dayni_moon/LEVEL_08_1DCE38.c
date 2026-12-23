/* RAC5 role
 * Symbol: func_1DCE38
 * Name: DrawColouredOrWaveMesh
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: medium
 * Behavior: Draws an object by the type word of its mesh. Type 0x10000004 is
 *   drawn with func_08DB40 after the render states are set and both colour
 *   words take the colour of the object's state; type 0x10000006 goes to
 *   func_1DC2D0. Other types draw nothing.
 * Evidence: The colour is written to D_0023F290 and D_0023F294, which the
 *   mesh draw reads, and func_0AB4B8 is switched on before and off after the
 *   draw. That the second type is a moving wave surface comes from func_1DC2D0
 *   and is an interpretation.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1DCE38; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1DCE38 */
typedef struct {
    char pad_00[4];
    int kind;
} Mesh;

typedef struct {
    char pad_00[4];
    Mesh *mesh;
    char pad_08[0x2C];
} Entry;

typedef struct {
    char pad_00[4];
    Entry *entries;
} Model;

typedef struct {
    char pad_00[0x106C];
    unsigned int color;
} State;

typedef struct {
    float matrix[16];
    Model *model;
    unsigned char entry;
    char pad_45[0x13];
    State *state;
    char pad_5C[0x18];
    unsigned short hidden_parts;
} Object;

typedef struct {
    unsigned int value;
} DrawColor;

extern DrawColor D_0023F290;
extern DrawColor D_0023F294;

extern void func_0B0150(int alpha);
extern void func_0AB4B8(int enabled);
extern void func_0AB208(int state);
extern void func_0AB228(int state);
extern void func_0AD538(void);
extern void func_08DB40(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_1DC2D0(Object *object, Mesh *mesh);

static __inline__ Mesh *GetMesh(const Object *object)
{
    return object->model->entries[object->entry].mesh;
}

void func_1DCE38(Object *object)
{
    State *state = object->state;
    Mesh *mesh = GetMesh(object);

    if (mesh->kind == 0x10000004) {
        func_0B0150(255);
        func_0AB4B8(1);
        func_0AB208(10);
        func_0AB228(11);
        func_0AB228(12);
        func_0AB228(13);
        func_0AB228(14);
        func_0AD538();
        D_0023F290.value = state->color;
        D_0023F294.value = state->color;
        func_08DB40(object, GetMesh(object), 0, ~object->hidden_parts, 1, 0, 1);
        func_0AB4B8(0);
    } else if (mesh->kind == 0x10000006) {
        func_1DC2D0(object, mesh);
    }
}
