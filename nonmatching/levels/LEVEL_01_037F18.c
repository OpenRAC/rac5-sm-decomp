/* USA LEVEL_01.REL 0x037F18, 428-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 412 bytes with 97 differing words,
 * first difference +0x0 in LEVEL_01.
 * Reconcile 0484B0 and 048218 prototypes first, then recover the scheduler
 * lifetime of the input axes across the callback and default paths.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad0[4];
    unsigned int input;
    unsigned char axis[4];
} Pad;

typedef struct InputActor InputActor;

typedef struct {
    char pad0[0x10];
    void (*read)(InputActor *);
} InputHandler;

struct InputActor {
    char pad0[0xc0];
    Vec4 direction;
    float magnitude;
    unsigned int raw_input, buttons;
    float axes[4];
    int pad_mask;
    int suppress_input;
    char padf4[0xce0];
    InputHandler *handler;
};

extern void func_03BE20(void *);
extern int func_087E48(void);
extern char *func_087E78(int);
extern int func_087F88(int);
extern unsigned int func_0881D8(Pad *);
extern unsigned int func_088218(Pad *);
extern float func_0484B0(InputActor *, Vec4 *, int, int, unsigned int, unsigned int);
extern float func_037488(long);
extern void func_037A60(InputActor *, float);
extern void func_040F28(InputActor *);
extern void func_04B4C0(char *);

void func_037F18(InputActor *actor, float dt)
{
    InputHandler *handler;
    int mask;
    Pad *pad;
    unsigned int x, y, secondary_x, secondary_y;

    func_03BE20(actor);
    handler = actor->handler;
    if (handler != 0 && handler->read != 0) {
        handler->read(actor);
        if (actor->suppress_input != 0)
            actor->raw_input = 0;
    } else {
        actor->direction.x = 0.0f;
        actor->direction.y = 0.0f;
        actor->direction.z = 0.0f;
        actor->direction.w = 0.0f;
        actor->magnitude = 0.0f;
        actor->raw_input = 0;
        actor->buttons = 0;
        actor->axes[0] = 0.0f;
        actor->axes[1] = 0.0f;
        actor->axes[2] = 0.0f;
        actor->axes[3] = 0.0f;
        actor->pad_mask = 0;

        mask = func_087E48();
        if (mask != 2 && mask != 0x10)
            mask = 2;
        pad = (Pad *)func_087E78(mask);
        actor->buttons = func_087F88(mask);
        x = func_0881D8(pad);
        y = pad->axis[1];
        secondary_x = func_088218(pad);
        secondary_y = pad->axis[3];
        actor->magnitude = func_0484B0(actor, &actor->direction, x, y, pad->input, actor->buttons);
        if (actor->suppress_input == 0)
            actor->raw_input = pad->input;
        actor->axes[0] = func_037488(x);
        actor->axes[1] = func_037488(y);
        actor->axes[2] = func_037488(secondary_x);
        actor->axes[3] = func_037488(secondary_y);
        actor->pad_mask = mask;
    }
    func_037A60(actor, dt);
    func_040F28(actor);
    func_04B4C0((char *)actor);
}
