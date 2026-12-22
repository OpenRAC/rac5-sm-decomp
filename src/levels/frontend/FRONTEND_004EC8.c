/* RAC5 role
 * Symbol: func_004EC8
 * Name: UpdateControllerPorts
 * Kind: descriptive
 * Subsystem: Input / Controller
 * Confidence: high
 * Behavior: Updates the input record of both controller ports once per call.
 *   It keeps the previous snapshot, asks for the pad state, switches a stable
 *   pad to its analog main mode once, and calls the installed callback when a
 *   pad was lost or came back. When a report is read it translates the button
 *   bits into the game's own button mask, takes the four stick axes in analog
 *   mode, derives pressed, released, held and idle buttons, converts the axes
 *   to floats and turns the left stick into direction bits, with the right
 *   stick standing in for the left one when a mapping flag asks for it. A
 *   repeat timer is counted down at the end and port 0 is selected again.
 * Evidence: scePadGetState, scePadSetMainMode and scePadRead are the named
 *   pad library imports. func_005590 selects the 0x240-byte record of a port
 *   in D_0002AD1C, func_004CC8 resets it when the pad is gone, func_005768
 *   converts an axis byte and func_0055B0 returns direction bits for a stick.
 *   The meaning of the bits 0x3110 of the mapping word and of the flag byte
 *   D_0002AD20 is unknown.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x004EC8; one complete USA placement
 */

/* FRONTEND.REL:0x004EC8 */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 frame;
    u32 buttons;
    u8 axes[4];
    char pad0c[4];
    u8 report[0x20];
    float axis_values[4];
    u8 connected;
    char pad41[3];
} PadSnapshot;

typedef struct {
    char pad00[0x100];
    u32 axis_mapping;
    PadSnapshot current;
    u32 last_frame;
    char pad14c[0x40];
    PadSnapshot previous;
    u32 pressed;
    u32 released;
    u32 held;
    u32 idle;
    char pad1e0[0x10];
    u32 stick_direction;
    u32 stick_pressed;
    u32 repeat_event;
    u32 repeat_timer;
    char pad200[0x20];
    u8 main_mode_set;
    char pad221[0x13];
    u8 initialized;
    u8 callback_pending;
    u8 axis_override;
} PadState;

extern struct {
    PadState *pad;
} D_0002AD1C;
extern u8 D_0002AD20;
extern void (*D_0002AD24)(int port, int slot);

extern int scePadGetState(int port, int slot);
extern int scePadSetMainMode(int port, int slot, int mode, int lock);
extern int scePadRead(int port, int slot, void *buffer);
extern float fabsf(float x);

extern void func_005590(unsigned int port);
extern void func_004CC8(int port, int preserve);
extern void func_002250();
extern float func_005768(u8 axis);
extern int func_0055B0(float x, float y);

static __inline__ int IsAtMost(float value, float limit)
{
    return fabsf(value) <= limit;
}

void func_004EC8(void)
{
    unsigned int port;

    for (port = 0; port < 2; ++port) {
        int state;
        u8 was_connected;
        u8 buttons_hi;
        u8 buttons_lo;
        int mode;
        u32 changed;
        int left_direction;
        int right_direction;

        func_005590(port);
        D_0002AD1C.pad->previous = D_0002AD1C.pad->current;
        state = scePadGetState(port, 0);
        if (!D_0002AD1C.pad->main_mode_set && state == 6) {
            int result = scePadSetMainMode(port, 0, 1, 3);
            if (result == 1)
                D_0002AD1C.pad->main_mode_set = result;
        }

        was_connected = D_0002AD1C.pad->current.connected;
        D_0002AD1C.pad->current.connected = state != 0;
        if (!D_0002AD1C.pad->current.connected) {
            u8 pending;
            if (D_0002AD1C.pad->initialized)
                D_0002AD1C.pad->callback_pending = 1;
            pending = D_0002AD1C.pad->callback_pending;
            func_004CC8(port, 1);
            D_0002AD1C.pad->callback_pending = pending;
            D_0002AD1C.pad->initialized = 0;
            if (D_0002AD1C.pad->callback_pending && D_0002AD24 != 0 && !D_0002AD20) {
                D_0002AD24(port, 0);
                D_0002AD1C.pad->callback_pending = 0;
            }
            continue;
        }

        D_0002AD1C.pad->initialized = D_0002AD1C.pad->current.connected || D_0002AD1C.pad->initialized;
        if (D_0002AD1C.pad->callback_pending && D_0002AD24 != 0 && !D_0002AD20) {
            D_0002AD24(port, 0);
            D_0002AD1C.pad->callback_pending = 0;
        }
        if (scePadRead(port, 0, D_0002AD1C.pad->current.report) == 0) {
            if (!was_connected)
                D_0002AD1C.pad->current.connected = 0;
            continue;
        }

        buttons_hi = ~D_0002AD1C.pad->current.report[2];
        mode = (D_0002AD1C.pad->current.report[1] & 0xF) * 2;
        buttons_lo = ~D_0002AD1C.pad->current.report[3];
        D_0002AD1C.pad->current.buttons = 0;
        if (buttons_hi & 1)
            D_0002AD1C.pad->current.buttons |= 1;
        if (buttons_hi & 8)
            D_0002AD1C.pad->current.buttons |= 8;
        if (buttons_hi & 0x10)
            D_0002AD1C.pad->current.buttons |= 0x10;
        if (buttons_hi & 0x20)
            D_0002AD1C.pad->current.buttons |= 0x20;
        if (buttons_hi & 0x40)
            D_0002AD1C.pad->current.buttons |= 0x40;
        if (buttons_hi & 0x80)
            D_0002AD1C.pad->current.buttons |= 0x80;
        if (buttons_lo & 1)
            D_0002AD1C.pad->current.buttons |= 0x400;
        if (buttons_lo & 2)
            D_0002AD1C.pad->current.buttons |= 0x800;
        if (buttons_lo & 4)
            D_0002AD1C.pad->current.buttons |= 0x100;
        if (buttons_lo & 8)
            D_0002AD1C.pad->current.buttons |= 0x200;
        if (buttons_lo & 0x10)
            D_0002AD1C.pad->current.buttons |= 0x1000;
        if (buttons_lo & 0x20)
            D_0002AD1C.pad->current.buttons |= 0x2000;
        if (buttons_lo & 0x40)
            D_0002AD1C.pad->current.buttons |= 0x4000;
        if (buttons_lo & 0x80)
            D_0002AD1C.pad->current.buttons |= 0x8000;
        if (buttons_hi & 2)
            D_0002AD1C.pad->current.buttons |= 0x40000;
        if (buttons_hi & 4)
            D_0002AD1C.pad->current.buttons |= 0x80000;

        if (mode >= 6) {
            D_0002AD1C.pad->current.axes[0] = D_0002AD1C.pad->current.report[6];
            D_0002AD1C.pad->current.axes[1] = D_0002AD1C.pad->current.report[7];
            D_0002AD1C.pad->current.axes[2] = D_0002AD1C.pad->current.report[4];
            D_0002AD1C.pad->current.axes[3] = D_0002AD1C.pad->current.report[5];
        }
        if ((buttons_hi | buttons_lo) != 0)
            func_002250();

        changed = D_0002AD1C.pad->current.buttons ^ D_0002AD1C.pad->previous.buttons;
        D_0002AD1C.pad->pressed = changed & D_0002AD1C.pad->current.buttons;
        D_0002AD1C.pad->released = changed & D_0002AD1C.pad->previous.buttons;
        D_0002AD1C.pad->held = D_0002AD1C.pad->previous.buttons & D_0002AD1C.pad->current.buttons;
        D_0002AD1C.pad->idle = ~(D_0002AD1C.pad->previous.buttons | D_0002AD1C.pad->current.buttons);

        D_0002AD1C.pad->current.axis_values[0] = func_005768(D_0002AD1C.pad->current.axes[0]);
        D_0002AD1C.pad->current.axis_values[1] = func_005768(D_0002AD1C.pad->current.axes[1]);
        D_0002AD1C.pad->current.axis_values[2] = func_005768(D_0002AD1C.pad->current.axes[2]);
        D_0002AD1C.pad->current.axis_values[3] = func_005768(D_0002AD1C.pad->current.axes[3]);

        if ((D_0002AD1C.pad->axis_mapping & 0x3110) != 0 || D_0002AD1C.pad->axis_override) {
            float right_x = D_0002AD1C.pad->current.axis_values[2];
            if ((right_x != 0.0f || D_0002AD1C.pad->current.axis_values[3] != 0.0f)
                && (u8)IsAtMost(D_0002AD1C.pad->current.axis_values[0], 0.00001f)
                && (u8)IsAtMost(D_0002AD1C.pad->current.axis_values[1], 0.00001f)) {
                D_0002AD1C.pad->current.axis_values[0] = right_x;
                D_0002AD1C.pad->current.axis_values[1] = D_0002AD1C.pad->current.axis_values[3];
                D_0002AD1C.pad->current.axes[0] = D_0002AD1C.pad->current.axes[2];
                D_0002AD1C.pad->current.axes[1] = D_0002AD1C.pad->current.axes[3];
                D_0002AD1C.pad->current.axis_values[2] = 0.0f;
                D_0002AD1C.pad->current.axis_values[3] = 0.0f;
                D_0002AD1C.pad->current.axes[2] = 0;
                D_0002AD1C.pad->current.axes[3] = 0;
            }
        }

        D_0002AD1C.pad->axis_override = 0;
        left_direction = func_0055B0(D_0002AD1C.pad->current.axis_values[0],
                                    D_0002AD1C.pad->current.axis_values[1]);
        right_direction = func_0055B0(D_0002AD1C.pad->current.axis_values[2],
                                     D_0002AD1C.pad->current.axis_values[3]);
        if ((left_direction | right_direction) != 0)
            func_002250();
        D_0002AD1C.pad->stick_pressed = left_direction & ~D_0002AD1C.pad->stick_direction;
        D_0002AD1C.pad->stick_direction |= left_direction;
        D_0002AD1C.pad->stick_direction &= left_direction;
        D_0002AD1C.pad->last_frame = D_0002AD1C.pad->current.frame;
        if (D_0002AD1C.pad->repeat_timer == 0)
            D_0002AD1C.pad->repeat_event = 0xFFFFFFFF;
        else
            --D_0002AD1C.pad->repeat_timer;
    }
    func_005590(0);
}
