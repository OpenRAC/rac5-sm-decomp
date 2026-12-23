/* RAC5 role
 * Symbol: func_1BCFB0
 * Name: DrawColouredOrWaveMesh
 * Kind: descriptive
 * Subsystem: Rendering / Object meshes
 * Confidence: medium
 * Behavior: Draws an object by the type word of its mesh. Type 0x10000004 is
 *   drawn with func_087BC0 after the render states are set and both colour
 *   words take the colour of the object's state; type 0x10000006 goes to
 *   func_1BC448. Other types draw nothing.
 * Evidence: The colour is written to D_0020A6D0 and D_0020A6D4, which the
 *   mesh draw reads, and func_0A2BC0 is switched on before and off after the
 *   draw. That the second type is a moving wave surface comes from func_1BC448
 *   and is an interpretation.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1BCFB0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1BCFB0 */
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

extern DrawColor D_0020A6D0;
extern DrawColor D_0020A6D4;

extern void func_0A7858(int alpha);
extern void func_0A2BC0(int enabled);
extern void func_0A2910(int state);
extern void func_0A2930(int state);
extern void func_0A4C40(void);
extern void func_087BC0(Object *object, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);
extern void func_1BC448(Object *object, Mesh *mesh);

static __inline__ Mesh *GetMesh(const Object *object)
{
    return object->model->entries[object->entry].mesh;
}

void func_1BCFB0(Object *object)
{
    State *state = object->state;
    Mesh *mesh = GetMesh(object);

    if (mesh->kind == 0x10000004) {
        func_0A7858(255);
        func_0A2BC0(1);
        func_0A2910(10);
        func_0A2930(11);
        func_0A2930(12);
        func_0A2930(13);
        func_0A2930(14);
        func_0A4C40();
        D_0020A6D0.value = state->color;
        D_0020A6D4.value = state->color;
        func_087BC0(object, GetMesh(object), 0, ~object->hidden_parts, 1, 0, 1);
        func_0A2BC0(0);
    } else if (mesh->kind == 0x10000006) {
        func_1BC448(object, mesh);
    }
}
