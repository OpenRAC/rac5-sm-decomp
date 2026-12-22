/* RAC5 role
 * Symbol: func_2030C8
 * Name: DrawPlacedModels
 * Kind: descriptive
 * Subsystem: Rendering / Lightweight models
 * Confidence: high
 * Behavior: Draws the model D_003EB090 at every placement in the owner's
 *   linked blocks. For each placement it moves the bounding sphere of the
 *   model to the placement, asks for its visibility, and when it is visible
 *   writes one 0x90-byte command with the placement, the color and the
 *   reciprocal scale. It leaves a block when the command buffer is full. At
 *   the end it advances the front of the buffer by the number of commands and
 *   submits them in one batch.
 * Evidence: func_137270 transforms the sphere center, func_039190 fills a
 *   command and func_03A098 submits a batch, all as in the instance renderer
 *   LEVEL_08_165FB8, which uses the same buffer D_00282388. LEVEL_08_201DB0 of
 *   the Corn source loads the model D_003EB090 and prepares the draw state
 *   D_003EB1A8. That the placements are corn plants is likely but not proven
 *   here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2030C8; one complete USA placement
 */

/* LEVEL_08.REL:0x2030C8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    int pad30;
} Placement;

typedef struct Block {
    struct Block *next;
    char pad04[8];
    Placement *items;
    int count;
} Block;

typedef struct {
    char pad00[8];
    Block *first;
} Owner;

typedef struct {
    int pad00;
    Vec3 center;
    float radius;
} Model;

typedef struct {
    char data[0x90];
} Command;

typedef struct {
    char pad0000[0x1A9C];
    Command *front;
    Command *back;
} Renderer;

typedef struct {
    int data[8];
} DrawState;

extern unsigned int *D_0024FC50;
extern Renderer D_00282388;
extern Model D_003EB090;
extern DrawState D_003EB1A8;

extern float sqrtf(float x);
extern int func_0833E8(Sphere *sphere);
extern void func_039190(Command *command, Model *model, Vec3 *rotation, Vec3 *position, unsigned int color, int mode, float scale);
extern void func_03A098(int blended, Command *commands, int count, Model *model, DrawState *state, int a5, int a6);
extern void func_137270(Vec3 *out, Placement *matrix, Vec3 *point);

void func_2030C8(Owner *owner)
{
    Sphere sphere;
    Vec3 center;
    Model *model = &D_003EB090;
    DrawState *state = &D_003EB1A8;
    Command *first = D_00282388.front;
    Command *last = first + (D_00282388.back - D_00282388.front);
    Command *command = first;
    unsigned int color;

    sphere.radius = model->radius;
    center = model->center;
    color = *D_0024FC50;
    if (first < last) {
        Block *block;
        int count;

        for (block = owner->first; block; block = block->next) {
            Placement *item = block->items;
            Placement *end = item + block->count;

            for (; item != end; item++) {
                int mode;

                func_137270(&sphere.center, item, &center);
                mode = func_0833E8(&sphere);
                if (mode) {
                    float scale = 1.0f / sqrtf(item->forward.x * item->forward.x + item->forward.y * item->forward.y + item->forward.z * item->forward.z);

                    func_039190(command, model, &item->right, &item->position, color, mode, scale);
                    command++;
                    if (command == last)
                        break;
                }
            }
        }
        count = command - first;
        D_00282388.front += count;
        if (count > 0)
            func_03A098(0, first, count, model, state, 0, 0);
    }
}
