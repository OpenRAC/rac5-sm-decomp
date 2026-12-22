/* RAC5 role
 * Symbol: func_080958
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
 *   by name for ports 0 and 1. func_0810F8 is the selection of the current
 *   controller record, func_0806F0 clears a record, func_0808C0 swaps
 *   direction bits, and func_081188 turns two axis values into direction bits.
 *   The purpose of the option bits, the timeout and the handler at D_001C6EE4
 *   is taken only from their use here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x080958; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x080958 */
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
} D_001C6EDC;
extern unsigned char D_001C6EE0;
extern void (*D_001C6EE4)(int port, int slot);

extern int scePadGetState(int port, int slot);
extern int scePadSetMainMode(int port, int slot, int mode, int lock);
extern int scePadRead(int port, int slot, void *data);
extern float fabsf(float x);

extern void func_0810F8(int index);
extern void func_0806F0(int index, int preserve);
extern void func_019D60(void);
extern int func_027930(unsigned int bit);
extern void func_0808C0(unsigned int *buttons);
extern float func_081370(unsigned char value);
extern int func_081188(float x, float y);

static inline int IsZero(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

static inline void ReportLoss(int port)
{
    if (D_001C6EDC.pad->lost != 0 && D_001C6EE4 != 0 && D_001C6EE0 == 0) {
        D_001C6EE4(port, 0);
        D_001C6EDC.pad->lost = 0;
    }
}

void func_080958(void)
{
    unsigned int port;

    for (port = 0; port < 2; port++) {
        int state;
        int connected;
        unsigned char active;

        func_0810F8(port);
        D_001C6EDC.pad->previous = D_001C6EDC.pad->input;
        state = scePadGetState(port, 0);
        if (D_001C6EDC.pad->locked == 0 && state == 6) {
            if (scePadSetMainMode(port, 0, 1, 3) == 1)
                D_001C6EDC.pad->locked = 1;
        }
        connected = D_001C6EDC.pad->input.connected;
        D_001C6EDC.pad->input.connected = state != 0;
        if (D_001C6EDC.pad->input.connected == 0) {
            unsigned char lost;

            if (D_001C6EDC.pad->active != 0)
                D_001C6EDC.pad->lost = 1;
            lost = D_001C6EDC.pad->lost;
            func_0806F0(port, 1);
            D_001C6EDC.pad->lost = lost;
            active = 0;
            D_001C6EDC.pad->active = active;
            ReportLoss(port);
        } else {
            active = 1;
            D_001C6EDC.pad->active = active;
            ReportLoss(port);
            if (scePadRead(port, 0, &D_001C6EDC.pad->input.data) == 0) {
                if (connected == 0)
                    D_001C6EDC.pad->input.connected = 0;
            } else {
                unsigned char low = ~D_001C6EDC.pad->input.data.buttons_low;
                int length = (D_001C6EDC.pad->input.data.mode & 0xF) * 2;
                unsigned char high = ~D_001C6EDC.pad->input.data.buttons_high;
                unsigned int changed;
                int left;
                int right;

                D_001C6EDC.pad->input.buttons = 0;
                if (low & 0x01)
                    D_001C6EDC.pad->input.buttons |= 0x1;
                if (low & 0x08)
                    D_001C6EDC.pad->input.buttons |= 0x8;
                if (low & 0x10)
                    D_001C6EDC.pad->input.buttons |= 0x10;
                if (low & 0x20)
                    D_001C6EDC.pad->input.buttons |= 0x20;
                if (low & 0x40)
                    D_001C6EDC.pad->input.buttons |= 0x40;
                if (low & 0x80)
                    D_001C6EDC.pad->input.buttons |= 0x80;
                if (high & 0x01)
                    D_001C6EDC.pad->input.buttons |= 0x400;
                if (high & 0x02)
                    D_001C6EDC.pad->input.buttons |= 0x800;
                if (high & 0x04)
                    D_001C6EDC.pad->input.buttons |= 0x100;
                if (high & 0x08)
                    D_001C6EDC.pad->input.buttons |= 0x200;
                if (high & 0x10)
                    D_001C6EDC.pad->input.buttons |= 0x1000;
                if (high & 0x20)
                    D_001C6EDC.pad->input.buttons |= 0x2000;
                if (high & 0x40)
                    D_001C6EDC.pad->input.buttons |= 0x4000;
                if (high & 0x80)
                    D_001C6EDC.pad->input.buttons |= 0x8000;
                if (low & 0x02)
                    D_001C6EDC.pad->input.buttons |= 0x40000;
                if (low & 0x04)
                    D_001C6EDC.pad->input.buttons |= 0x80000;
                if (length >= 6) {
                    D_001C6EDC.pad->input.left_x = D_001C6EDC.pad->input.data.left_x;
                    D_001C6EDC.pad->input.left_y = D_001C6EDC.pad->input.data.left_y;
                    D_001C6EDC.pad->input.right_x = D_001C6EDC.pad->input.data.right_x;
                    D_001C6EDC.pad->input.right_y = D_001C6EDC.pad->input.data.right_y;
                }
                if (low | high)
                    func_019D60();
                changed = D_001C6EDC.pad->input.buttons ^ D_001C6EDC.pad->previous.buttons;
                D_001C6EDC.pad->pressed = changed & D_001C6EDC.pad->input.buttons;
                D_001C6EDC.pad->released = changed & D_001C6EDC.pad->previous.buttons;
                D_001C6EDC.pad->held = D_001C6EDC.pad->previous.buttons & D_001C6EDC.pad->input.buttons;
                D_001C6EDC.pad->idle = ~(D_001C6EDC.pad->previous.buttons | D_001C6EDC.pad->input.buttons);
                if (func_027930(6) && D_001C6EDC.pad->options != 0x4000 && D_001C6EDC.pad->options != 0x200) {
                    D_001C6EDC.pad->input.left_x = 255 - D_001C6EDC.pad->input.left_x;
                    D_001C6EDC.pad->input.left_y = 255 - D_001C6EDC.pad->input.left_y;
                    func_0808C0(&D_001C6EDC.pad->input.buttons);
                    func_0808C0(&D_001C6EDC.pad->released);
                    func_0808C0(&D_001C6EDC.pad->pressed);
                    func_0808C0(&D_001C6EDC.pad->held);
                    func_0808C0(&D_001C6EDC.pad->idle);
                }
                D_001C6EDC.pad->input.left_axis_x = func_081370(D_001C6EDC.pad->input.left_x);
                D_001C6EDC.pad->input.left_axis_y = func_081370(D_001C6EDC.pad->input.left_y);
                D_001C6EDC.pad->input.right_axis_x = func_081370(D_001C6EDC.pad->input.right_x);
                D_001C6EDC.pad->input.right_axis_y = func_081370(D_001C6EDC.pad->input.right_y);
                if ((D_001C6EDC.pad->options & 0x3110) || D_001C6EDC.pad->mirror) {
                    if ((D_001C6EDC.pad->input.right_axis_x != 0.0f || D_001C6EDC.pad->input.right_axis_y != 0.0f)
                        && (unsigned char)IsZero(D_001C6EDC.pad->input.left_axis_x)
                        && (unsigned char)IsZero(D_001C6EDC.pad->input.left_axis_y)) {
                        D_001C6EDC.pad->input.left_axis_x = D_001C6EDC.pad->input.right_axis_x;
                        D_001C6EDC.pad->input.left_axis_y = D_001C6EDC.pad->input.right_axis_y;
                        D_001C6EDC.pad->input.left_x = D_001C6EDC.pad->input.right_x;
                        D_001C6EDC.pad->input.left_y = D_001C6EDC.pad->input.right_y;
                        D_001C6EDC.pad->input.right_axis_x = 0.0f;
                        D_001C6EDC.pad->input.right_axis_y = 0.0f;
                        D_001C6EDC.pad->input.right_x = 0;
                        D_001C6EDC.pad->input.right_y = 0;
                    }
                }
                D_001C6EDC.pad->mirror = 0;
                left = func_081188(D_001C6EDC.pad->input.left_axis_x, D_001C6EDC.pad->input.left_axis_y);
                right = func_081188(D_001C6EDC.pad->input.right_axis_x, D_001C6EDC.pad->input.right_axis_y);
                if (left | right)
                    func_019D60();
                D_001C6EDC.pad->stick_pressed = left & ~D_001C6EDC.pad->stick;
                D_001C6EDC.pad->stick |= left;
                D_001C6EDC.pad->stick &= left;
                D_001C6EDC.pad->center.time = D_001C6EDC.pad->input.time;
                if (D_001C6EDC.pad->delay == 0)
                    D_001C6EDC.pad->timeout = 0xFFFFFFFF;
                else
                    D_001C6EDC.pad->delay--;
            }
        }
    }
    func_0810F8(0);
}
