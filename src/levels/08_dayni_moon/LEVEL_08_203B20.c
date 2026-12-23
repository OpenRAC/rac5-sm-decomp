/* RAC5 role
 * Symbol: func_203B20
 * Name: DrawEmitterModels
 * Kind: descriptive
 * Subsystem: Rendering / Lightweight models
 * Confidence: high
 * Behavior: Draws the model of an emitter at every particle of its linked
 *   blocks. For each particle it moves the bounding sphere of the model, asks
 *   for its visibility and writes one command with the reciprocal scale while
 *   the command buffer has room. At the end it advances the front of the
 *   buffer and submits the commands in one batch.
 * Evidence: func_137108 transforms a point, func_0833E8 tests a sphere,
 *   func_039160 fills a command and func_03A098 submits a batch, as in
 *   LEVEL_08:0x2030C8 with the same buffer D_00282388. The emitter descriptor
 *   holds this function next to the particle update at LEVEL_08:0x203858.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x203B20; one complete USA placement
 */

/* LEVEL_08.REL:0x203B20 */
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
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[0x34];
} Placement;

typedef struct Block {
    struct Block *next;
    char pad04[8];
    Placement *items;
    int count;
} Block;

typedef struct {
    int pad00;
    Vec3 center;
    float radius;
    char pad14[0x9C];
} Model;

typedef struct {
    int data[8];
} DrawState;

typedef struct {
    char pad00[8];
    Block *first;
    char pad0C[0x10];
    Model model;
    DrawState state;
} Owner;

typedef struct {
    char data[0x90];
} Command;

typedef struct {
    char pad0000[0x1A9C];
    Command *front;
    Command *back;
} Renderer;

extern unsigned int *D_0024FC50;
extern Renderer D_00282388;

extern float sqrtf(float x);
extern int func_0833E8(Sphere *sphere);
extern void func_039160(Command *command, Model *model, Placement *placement, unsigned int color, int mode, float scale);
extern void func_03A098(int blended, Command *commands, int count, Model *model, DrawState *state, int a5, int a6);
extern void func_137108(Vec3 *out, const Matrix *matrix, const Vec3 *v);

void func_203B20(Owner *owner)
{
    Sphere sphere;
    Vec3 center;
    Model *model = &owner->model;
    DrawState *state = &owner->state;
    Command *first = D_00282388.front;
    Command *last = first + (D_00282388.back - D_00282388.front);
    Command *command = first;
    unsigned int color;
    Block *block;
    int count;

    sphere.radius = owner->model.radius;
    center = owner->model.center;
    color = *D_0024FC50;
    for (block = owner->first; block; block = block->next) {
        Placement *item = block->items;
        Placement *end = item + block->count;

        for (; item != end; item++) {
            int mode;

            func_137108(&sphere.center, (Matrix *)item, &center);
            mode = func_0833E8(&sphere);
            if (mode) {
                float scale = 1.0f / sqrtf(item->forward.x * item->forward.x + item->forward.y * item->forward.y + item->forward.z * item->forward.z);

                if (command == last)
                    break;
                func_039160(command, model, item, color, mode, scale);
                command++;
            }
        }
    }
    count = command - first;
    D_00282388.front += count;
    if (count > 0)
        func_03A098(0, first, count, model, state, 0, 0);
}
