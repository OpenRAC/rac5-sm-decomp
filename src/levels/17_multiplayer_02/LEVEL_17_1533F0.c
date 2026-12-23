/* RAC5 role
 * Symbol: func_1533F0
 * Name: DrawLevelWater
 * Kind: descriptive
 * Subsystem: Level logic / Multiplayer water
 * Confidence: high
 * Behavior: Draw callback of the water object of the second multiplayer
 *   level. It sets the drawing state (white color, blending, texture repeat,
 *   no depth writes), activates one texture and draws the mesh of the object
 *   twice with the hidden parts masked out: the first pass without the
 *   materials of the mesh and with the scroll value of the state, the second
 *   pass with the materials and the scroll value of the object. At the end it
 *   resets the texture offset and allows depth writes again.
 * Evidence: LevelMP02Water::update registers this function as the draw
 *   callback of the object and moves both scroll values each frame.
 *   func_077A80 draws a tie mesh with a part mask and a material flag,
 *   func_08F338 is TexOffset and func_090BC0 is SYSTEM_SetDepthWrite. The
 *   meaning of some state values for the empty functions is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1533F0; one complete USA placement
 */

/* LEVEL_17.REL:0x1533F0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct Mesh Mesh;

typedef struct {
    int pad00;
    Mesh *mesh;
    char pad08[0x2C];
} Part;

typedef struct {
    int pad00;
    Part *parts;
} Model;

typedef struct {
    float splash;
    float scroll;
} State;

typedef struct {
    Matrix matrix;
    Model *model;
    unsigned char part;
    char pad45[0x13];
    State *state;
    char pad5C[0x14];
    float scroll;
    unsigned short hidden;
} Object;

extern unsigned int D_001B123C;

extern void func_08F0C0(int function);
extern void func_08F0E0(unsigned int function);
extern void func_08F1E0(unsigned int color);
extern void func_08F228(unsigned int color);
extern void func_08F230(int a);
extern void func_08F240(int a, int b);
extern void func_08F248(int a, int b);
extern void func_08F250(int a, int b);
extern void func_08F260(float u, float v);
extern void func_08F280(void);
extern void func_08F338(float u, float v);
extern void func_08F368(int function, int reference, int mask);
extern void func_08F380(int a);
extern void func_08F388(int a, int b, int c, int d, int e);
extern void func_090BC0(int enable);
extern void func_091678(unsigned int texture);
extern void func_077A80(Matrix *matrix, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights);

void func_1533F0(Object *object)
{
    State *state = object->state;
    Mesh *mesh = object->model->parts[object->part].mesh;

    func_08F0E0(5);
    func_08F1E0(0xFFFFFFFF);
    func_08F228(0xFF7F7F7F);
    func_08F230(0);
    func_08F0C0(4);
    func_08F388(0, 2, 3, 0, 0);
    func_08F0C0(0);
    func_08F0C0(9);
    func_08F240(1, 1);
    func_08F248(0, 1);
    func_08F250(0, 0);
    func_08F0E0(10);
    func_08F260(1.0f, 1.0f);
    func_08F0C0(1);
    func_08F380(1);
    func_090BC0(0);
    func_08F368(6, 0, 0xFF);
    func_08F338(0.0f, state->scroll);
    func_08F280();
    func_091678(D_001B123C);
    func_077A80(&object->matrix, mesh, 0, ~object->hidden, 0, 1, 1);
    func_08F338(0.0f, object->scroll);
    func_077A80(&object->matrix, mesh, 0, ~object->hidden, 1, 1, 1);
    func_08F338(0.0f, 0.0f);
    func_08F380(0);
    func_090BC0(1);
}
