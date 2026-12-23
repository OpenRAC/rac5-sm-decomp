/* RAC5 role
 * Symbol: func_1B7390
 * Name: DrawColouredOrWaveMesh
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: medium
 * Behavior: Draws an object by the type word of its mesh. Type 0x10000004 is
 *   drawn with func_085E58 after the render states are set and both colour
 *   words take the colour of the object's state; type 0x10000006 goes to
 *   func_1B6828. Other types draw nothing.
 * Evidence: The colour is written to D_001FF3D0 and D_001FF3D4, which the
 *   mesh draw reads, and func_0A1CD8 is switched on before and off after the
 *   draw. That the second type is a moving wave surface comes from func_1B6828
 *   and is an interpretation.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B7390; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B7390 */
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

extern DrawColor D_001FF3D0;
extern DrawColor D_001FF3D4;

extern void func_0A6970(int alpha);
extern void func_0A1CD8(int enabled);
extern void func_0A1A28(int state);
extern void func_0A1A48(int state);
extern void func_0A3D58(void);
extern void func_085E58(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_1B6828(Object *object, Mesh *mesh);

static __inline__ Mesh *GetMesh(const Object *object)
{
    return object->model->entries[object->entry].mesh;
}

void func_1B7390(Object *object)
{
    State *state = object->state;
    Mesh *mesh = GetMesh(object);

    if (mesh->kind == 0x10000004) {
        func_0A6970(255);
        func_0A1CD8(1);
        func_0A1A28(10);
        func_0A1A48(11);
        func_0A1A48(12);
        func_0A1A48(13);
        func_0A1A48(14);
        func_0A3D58();
        D_001FF3D0.value = state->color;
        D_001FF3D4.value = state->color;
        func_085E58(object, GetMesh(object), 0, ~object->hidden_parts, 1, 0, 1);
        func_0A1CD8(0);
    } else if (mesh->kind == 0x10000006) {
        func_1B6828(object, mesh);
    }
}
