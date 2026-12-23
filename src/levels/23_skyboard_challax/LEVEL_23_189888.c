/* RAC5 role
 * Symbol: func_189888
 * Name: DrawColouredOrWaveMesh
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: medium
 * Behavior: Draws an object by the type word of its mesh. Type 0x10000004 is
 *   drawn with func_07B9B0 after the render states are set and both colour
 *   words take the colour of the object's state; type 0x10000006 goes to
 *   func_188D20. Other types draw nothing.
 * Evidence: The colour is written to D_001C97D0 and D_001C97D4, which the
 *   mesh draw reads, and func_097900 is switched on before and off after the
 *   draw. That the second type is a moving wave surface comes from func_188D20
 *   and is an interpretation.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x189888; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x189888 */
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

extern DrawColor D_001C97D0;
extern DrawColor D_001C97D4;

extern void func_09C598(int alpha);
extern void func_097900(int enabled);
extern void func_097650(int state);
extern void func_097670(int state);
extern void func_099980(void);
extern void func_07B9B0(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_188D20(Object *object, Mesh *mesh);

static __inline__ Mesh *GetMesh(const Object *object)
{
    return object->model->entries[object->entry].mesh;
}

void func_189888(Object *object)
{
    State *state = object->state;
    Mesh *mesh = GetMesh(object);

    if (mesh->kind == 0x10000004) {
        func_09C598(255);
        func_097900(1);
        func_097650(10);
        func_097670(11);
        func_097670(12);
        func_097670(13);
        func_097670(14);
        func_099980();
        D_001C97D0.value = state->color;
        D_001C97D4.value = state->color;
        func_07B9B0(object, GetMesh(object), 0, ~object->hidden_parts, 1, 0, 1);
        func_097900(0);
    } else if (mesh->kind == 0x10000006) {
        func_188D20(object, mesh);
    }
}
