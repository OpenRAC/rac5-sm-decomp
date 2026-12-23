/* RAC5 role
 * Symbol: func_19A7C0
 * Name: DrawColouredOrWaveMesh
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: medium
 * Behavior: Draws an object by the type word of its mesh. Type 0x10000004 is
 *   drawn with func_0824A8 after the render states are set and both colour
 *   words take the colour of the object's state; type 0x10000006 goes to
 *   func_199C58. Other types draw nothing.
 * Evidence: The colour is written to D_001E01D0 and D_001E01D4, which the
 *   mesh draw reads, and func_09DE70 is switched on before and off after the
 *   draw. That the second type is a moving wave surface comes from func_199C58
 *   and is an interpretation.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x19A7C0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x19A7C0 */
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

extern DrawColor D_001E01D0;
extern DrawColor D_001E01D4;

extern void func_0A2B08(int alpha);
extern void func_09DE70(int enabled);
extern void func_09DBC0(int state);
extern void func_09DBE0(int state);
extern void func_09FEF0(void);
extern void func_0824A8(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_199C58(Object *object, Mesh *mesh);

static __inline__ Mesh *GetMesh(const Object *object)
{
    return object->model->entries[object->entry].mesh;
}

void func_19A7C0(Object *object)
{
    State *state = object->state;
    Mesh *mesh = GetMesh(object);

    if (mesh->kind == 0x10000004) {
        func_0A2B08(255);
        func_09DE70(1);
        func_09DBC0(10);
        func_09DBE0(11);
        func_09DBE0(12);
        func_09DBE0(13);
        func_09DBE0(14);
        func_09FEF0();
        D_001E01D0.value = state->color;
        D_001E01D4.value = state->color;
        func_0824A8(object, GetMesh(object), 0, ~object->hidden_parts, 1, 0, 1);
        func_09DE70(0);
    } else if (mesh->kind == 0x10000006) {
        func_199C58(object, mesh);
    }
}
