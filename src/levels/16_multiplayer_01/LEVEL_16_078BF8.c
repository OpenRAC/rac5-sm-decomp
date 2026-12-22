/* RAC5 role
 * Symbol: func_078BF8
 * Name: UpdateControllers
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Reads both controllers once. For each port it keeps the last
 *   input as the previous one, asks for the controller state and locks the
 *   analog mode when the controller is ready. When a controller was lost it
 *   clears the record, remembers the loss and reports it to the registered
 *   handler. Otherwise it reads the raw data, turns the two inverted button
 *   bytes into the button set of the game, copies the stick bytes and derives
 *   the pressed, released, held and idle sets. An option swaps the directions,
 *   and in some modes the right stick replaces an unused left stick. The stick
 *   bytes become axis values and direction flags, and a delay counter is
 *   stepped.
 * Evidence: The body calls scePadGetState, scePadSetMainMode and scePadRead
 *   by name for ports 0 and 1. func_079398 is the selection of the current
 *   controller record, func_078968 clears a record, func_078B60 swaps
 *   direction bits, and func_079428 turns two axis values into direction bits.
 *   The purpose of the option bits, the timeout and the handler at D_001A4294
 *   is taken only from their use here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x078BF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x078BF8 */
typedef struct PadData {
    unsigned char status;
    unsigned char mode;
    unsigned char buttons_low;
    unsigned char buttons_high;
    unsigned char right_x;
    unsigned char right_y;
    unsigned char left_x;
    unsigned char left_y;
    unsigned char pressure[24];
} PadData;

typedef struct PadInput {
    unsigned int time;
    unsigned int buttons;
    unsigned char left_x;
    unsigned char left_y;
    unsigned char right_x;
    unsigned char right_y;
    char pad0C[4];
    PadData data;
    float left_axis_x;
    float left_axis_y;
    float right_axis_x;
    float right_axis_y;
    unsigned char connected;
    char pad41[3];
} PadInput;

typedef struct Pad {
    unsigned char buffer[0x100];
    unsigned int options;
    PadInput input;
    PadInput center;
    PadInput previous;
    unsigned int pressed;
    unsigned int released;
    unsigned int held;
    unsigned int idle;
    char pad1E0[0x10];
    unsigned int stick;
    unsigned int stick_pressed;
    unsigned int timeout;
    unsigned int delay;
    char pad200[0x20];
    unsigned char locked;
    char pad221[0x13];
    unsigned char active;
    unsigned char lost;
    unsigned char mirror;
    char pad237[9];
} Pad;

extern struct {
    Pad *pad;
} D_001A428C;
extern unsigned char D_001A4290;
extern void (*D_001A4294)(int port, int slot);

extern int scePadGetState(int port, int slot);
extern int scePadSetMainMode(int port, int slot, int mode, int lock);
extern int scePadRead(int port, int slot, void *data);
extern float fabsf(float x);

extern void func_079398(int index);
extern void func_078968(int index, int preserve);
extern void func_019DE0(void);
extern int func_027E38(unsigned int bit);
extern void func_078B60(unsigned int *buttons);
extern float func_0796A8(unsigned char value);
extern int func_079428(float x, float y);

static inline int IsZero(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

static inline void ReportLoss(int port)
{
    if (D_001A428C.pad->lost != 0 && D_001A4294 != 0 && D_001A4290 == 0) {
        D_001A4294(port, 0);
        D_001A428C.pad->lost = 0;
    }
}

void func_078BF8(void)
{
    unsigned int port;

    for (port = 0; port < 2; port++) {
        int state;
        int connected;
        unsigned char active;

        func_079398(port);
        D_001A428C.pad->previous = D_001A428C.pad->input;
        state = scePadGetState(port, 0);
        if (D_001A428C.pad->locked == 0 && state == 6) {
            if (scePadSetMainMode(port, 0, 1, 3) == 1)
                D_001A428C.pad->locked = 1;
        }
        connected = D_001A428C.pad->input.connected;
        D_001A428C.pad->input.connected = state != 0;
        if (D_001A428C.pad->input.connected == 0) {
            unsigned char lost;

            if (D_001A428C.pad->active != 0)
                D_001A428C.pad->lost = 1;
            lost = D_001A428C.pad->lost;
            func_078968(port, 1);
            D_001A428C.pad->lost = lost;
            active = 0;
            D_001A428C.pad->active = active;
            ReportLoss(port);
        } else {
            active = 1;
            D_001A428C.pad->active = active;
            ReportLoss(port);
            if (scePadRead(port, 0, &D_001A428C.pad->input.data) == 0) {
                if (connected == 0)
                    D_001A428C.pad->input.connected = 0;
            } else {
                unsigned char low = ~D_001A428C.pad->input.data.buttons_low;
                int length = (D_001A428C.pad->input.data.mode & 0xF) * 2;
                unsigned char high = ~D_001A428C.pad->input.data.buttons_high;
                unsigned int changed;
                int left;
                int right;

                D_001A428C.pad->input.buttons = 0;
                if (low & 0x01)
                    D_001A428C.pad->input.buttons |= 0x1;
                if (low & 0x08)
                    D_001A428C.pad->input.buttons |= 0x8;
                if (low & 0x10)
                    D_001A428C.pad->input.buttons |= 0x10;
                if (low & 0x20)
                    D_001A428C.pad->input.buttons |= 0x20;
                if (low & 0x40)
                    D_001A428C.pad->input.buttons |= 0x40;
                if (low & 0x80)
                    D_001A428C.pad->input.buttons |= 0x80;
                if (high & 0x01)
                    D_001A428C.pad->input.buttons |= 0x400;
                if (high & 0x02)
                    D_001A428C.pad->input.buttons |= 0x800;
                if (high & 0x04)
                    D_001A428C.pad->input.buttons |= 0x100;
                if (high & 0x08)
                    D_001A428C.pad->input.buttons |= 0x200;
                if (high & 0x10)
                    D_001A428C.pad->input.buttons |= 0x1000;
                if (high & 0x20)
                    D_001A428C.pad->input.buttons |= 0x2000;
                if (high & 0x40)
                    D_001A428C.pad->input.buttons |= 0x4000;
                if (high & 0x80)
                    D_001A428C.pad->input.buttons |= 0x8000;
                if (low & 0x02)
                    D_001A428C.pad->input.buttons |= 0x40000;
                if (low & 0x04)
                    D_001A428C.pad->input.buttons |= 0x80000;
                if (length >= 6) {
                    D_001A428C.pad->input.left_x = D_001A428C.pad->input.data.left_x;
                    D_001A428C.pad->input.left_y = D_001A428C.pad->input.data.left_y;
                    D_001A428C.pad->input.right_x = D_001A428C.pad->input.data.right_x;
                    D_001A428C.pad->input.right_y = D_001A428C.pad->input.data.right_y;
                }
                if (low | high)
                    func_019DE0();
                changed = D_001A428C.pad->input.buttons ^ D_001A428C.pad->previous.buttons;
                D_001A428C.pad->pressed = changed & D_001A428C.pad->input.buttons;
                D_001A428C.pad->released = changed & D_001A428C.pad->previous.buttons;
                D_001A428C.pad->held = D_001A428C.pad->previous.buttons & D_001A428C.pad->input.buttons;
                D_001A428C.pad->idle = ~(D_001A428C.pad->previous.buttons | D_001A428C.pad->input.buttons);
                if (func_027E38(6) && D_001A428C.pad->options != 0x4000 && D_001A428C.pad->options != 0x200) {
                    D_001A428C.pad->input.left_x = 255 - D_001A428C.pad->input.left_x;
                    D_001A428C.pad->input.left_y = 255 - D_001A428C.pad->input.left_y;
                    func_078B60(&D_001A428C.pad->input.buttons);
                    func_078B60(&D_001A428C.pad->released);
                    func_078B60(&D_001A428C.pad->pressed);
                    func_078B60(&D_001A428C.pad->held);
                    func_078B60(&D_001A428C.pad->idle);
                }
                D_001A428C.pad->input.left_axis_x = func_0796A8(D_001A428C.pad->input.left_x);
                D_001A428C.pad->input.left_axis_y = func_0796A8(D_001A428C.pad->input.left_y);
                D_001A428C.pad->input.right_axis_x = func_0796A8(D_001A428C.pad->input.right_x);
                D_001A428C.pad->input.right_axis_y = func_0796A8(D_001A428C.pad->input.right_y);
                if ((D_001A428C.pad->options & 0x3110) || D_001A428C.pad->mirror) {
                    if ((D_001A428C.pad->input.right_axis_x != 0.0f || D_001A428C.pad->input.right_axis_y != 0.0f)
                        && (unsigned char)IsZero(D_001A428C.pad->input.left_axis_x)
                        && (unsigned char)IsZero(D_001A428C.pad->input.left_axis_y)) {
                        D_001A428C.pad->input.left_axis_x = D_001A428C.pad->input.right_axis_x;
                        D_001A428C.pad->input.left_axis_y = D_001A428C.pad->input.right_axis_y;
                        D_001A428C.pad->input.left_x = D_001A428C.pad->input.right_x;
                        D_001A428C.pad->input.left_y = D_001A428C.pad->input.right_y;
                        D_001A428C.pad->input.right_axis_x = 0.0f;
                        D_001A428C.pad->input.right_axis_y = 0.0f;
                        D_001A428C.pad->input.right_x = 0;
                        D_001A428C.pad->input.right_y = 0;
                    }
                }
                D_001A428C.pad->mirror = 0;
                left = func_079428(D_001A428C.pad->input.left_axis_x, D_001A428C.pad->input.left_axis_y);
                right = func_079428(D_001A428C.pad->input.right_axis_x, D_001A428C.pad->input.right_axis_y);
                if (left | right)
                    func_019DE0();
                D_001A428C.pad->stick_pressed = left & ~D_001A428C.pad->stick;
                D_001A428C.pad->stick |= left;
                D_001A428C.pad->stick &= left;
                D_001A428C.pad->center.time = D_001A428C.pad->input.time;
                if (D_001A428C.pad->delay == 0)
                    D_001A428C.pad->timeout = 0xFFFFFFFF;
                else
                    D_001A428C.pad->delay--;
            }
        }
    }
    func_079398(0);
}
