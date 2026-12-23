/* RAC5 role
 * Symbol: func_186AC0
 * Name: DrawColouredOrWaveMesh
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: medium
 * Behavior: Draws an object by the type word of its mesh. Type 0x10000004 is
 *   drawn with func_07ED90 after the render states are set and both colour
 *   words take the colour of the object's state; type 0x10000006 goes to
 *   func_185F58. Other types draw nothing.
 * Evidence: The colour is written to D_001C7050 and D_001C7054, which the
 *   mesh draw reads, and func_09A438 is switched on before and off after the
 *   draw. That the second type is a moving wave surface comes from func_185F58
 *   and is an interpretation.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x186AC0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x186AC0 */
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

extern DrawColor D_001C7050;
extern DrawColor D_001C7054;

extern void func_09F0D0(int alpha);
extern void func_09A438(int enabled);
extern void func_09A188(int state);
extern void func_09A1A8(int state);
extern void func_09C4B8(void);
extern void func_07ED90(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_185F58(Object *object, Mesh *mesh);

static __inline__ Mesh *GetMesh(const Object *object)
{
    return object->model->entries[object->entry].mesh;
}

void func_186AC0(Object *object)
{
    State *state = object->state;
    Mesh *mesh = GetMesh(object);

    if (mesh->kind == 0x10000004) {
        func_09F0D0(255);
        func_09A438(1);
        func_09A188(10);
        func_09A1A8(11);
        func_09A1A8(12);
        func_09A1A8(13);
        func_09A1A8(14);
        func_09C4B8();
        D_001C7050.value = state->color;
        D_001C7054.value = state->color;
        func_07ED90(object, GetMesh(object), 0, ~object->hidden_parts, 1, 0, 1);
        func_09A438(0);
    } else if (mesh->kind == 0x10000006) {
        func_185F58(object, mesh);
    }
}
