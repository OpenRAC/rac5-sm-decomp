/* USA FRONTEND.REL:0x004EC8. Updates the input snapshots for both ports.
 * Default GNU EE link: 1556/1712 bytes, first difference +0x0.
 * Reconcile the axis converter ABI and the snapshot copy before retrying.
 */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 frame;
    u32 buttons;
    u8 axes[4];
    char reserved0c[4];
    u8 report[0x20];
    float axis_values[4];
    u8 connected;
    char reserved41[3];
} PadSnapshot;

typedef struct {
    char reserved00[0x100];
    u32 axis_mapping;
    PadSnapshot current;
    u32 last_frame;
    char reserved14c[0x40];
    PadSnapshot previous;
    u32 pressed;
    u32 released;
    u32 held;
    u32 idle;
    char reserved1e0[0x10];
    u32 stick_direction;
    u32 stick_pressed;
    u32 repeat_event;
    u32 repeat_timer;
    char reserved200[0x20];
    u8 main_mode_set;
    char reserved221[0x13];
    u8 initialized;
    u8 callback_pending;
    u8 axis_override;
} PadState;

extern PadState *D_0002AD1C;
extern u8 D_0002AD20;
extern void (*D_0002AD24)(int port, int slot);

extern int scePadGetState(int port, int slot);
extern int scePadSetMainMode(int port, int slot, int mode, int lock);
extern int scePadRead(int port, int slot, void *buffer);
extern float fabsf(float);

extern void func_005590(unsigned int port);
extern void func_004CC8(int port, int preserve);
extern void func_002250(void);
extern float func_005768(u8 axis);
extern int func_0055B0(float x, float y);

void func_004EC8(void)
{
    unsigned int port;

    for (port = 0; port < 2; ++port) {
        int state;
        u8 was_connected;
        u8 buttons_hi;
        u8 buttons_lo;
        u8 mode;
        u32 changed;
        int left_direction;
        int right_direction;

        func_005590(port);
        D_0002AD1C->previous = D_0002AD1C->current;
        state = scePadGetState(port, 0);
        if (!D_0002AD1C->main_mode_set && state == 6) {
            int result = scePadSetMainMode(port, 0, 1, 3);
            if (result == 1)
                D_0002AD1C->main_mode_set = result;
        }

        was_connected = D_0002AD1C->current.connected;
        D_0002AD1C->current.connected = state != 0;
        if (!D_0002AD1C->current.connected) {
            u8 pending;
            if (D_0002AD1C->initialized)
                D_0002AD1C->callback_pending = 1;
            pending = D_0002AD1C->callback_pending;
            func_004CC8(port, 1);
            D_0002AD1C->callback_pending = pending;
            D_0002AD1C->initialized = 0;
            if (D_0002AD1C->callback_pending && D_0002AD24 != 0 && !D_0002AD20) {
                D_0002AD24(port, 0);
                D_0002AD1C->callback_pending = 0;
            }
            continue;
        }

        D_0002AD1C->initialized = 1;
        if (D_0002AD1C->callback_pending && D_0002AD24 != 0 && !D_0002AD20) {
            D_0002AD24(port, 0);
            D_0002AD1C->callback_pending = 0;
        }
        if (scePadRead(port, 0, D_0002AD1C->current.report) == 0) {
            if (!was_connected)
                D_0002AD1C->current.connected = 0;
            continue;
        }

        buttons_hi = ~D_0002AD1C->current.report[2];
        mode = D_0002AD1C->current.report[1] & 0xF;
        buttons_lo = ~D_0002AD1C->current.report[3];
        D_0002AD1C->current.buttons = 0;
        if (buttons_hi & 1)
            D_0002AD1C->current.buttons |= 1;
        if (buttons_hi & 8)
            D_0002AD1C->current.buttons |= 8;
        if (buttons_hi & 0x10)
            D_0002AD1C->current.buttons |= 0x10;
        if (buttons_hi & 0x20)
            D_0002AD1C->current.buttons |= 0x20;
        if (buttons_hi & 0x40)
            D_0002AD1C->current.buttons |= 0x40;
        if (buttons_hi & 0x80)
            D_0002AD1C->current.buttons |= 0x80;
        if (buttons_lo & 1)
            D_0002AD1C->current.buttons |= 0x400;
        if (buttons_lo & 2)
            D_0002AD1C->current.buttons |= 0x800;
        if (buttons_lo & 4)
            D_0002AD1C->current.buttons |= 0x100;
        if (buttons_lo & 8)
            D_0002AD1C->current.buttons |= 0x200;
        if (buttons_lo & 0x10)
            D_0002AD1C->current.buttons |= 0x1000;
        if (buttons_lo & 0x20)
            D_0002AD1C->current.buttons |= 0x2000;
        if (buttons_lo & 0x40)
            D_0002AD1C->current.buttons |= 0x4000;
        if (buttons_lo & 0x80)
            D_0002AD1C->current.buttons |= 0x8000;
        if (buttons_hi & 2)
            D_0002AD1C->current.buttons |= 0x40000;
        if (buttons_hi & 4)
            D_0002AD1C->current.buttons |= 0x80000;

        if (mode >= 3) {
            D_0002AD1C->current.axes[0] = D_0002AD1C->current.report[6];
            D_0002AD1C->current.axes[1] = D_0002AD1C->current.report[7];
            D_0002AD1C->current.axes[2] = D_0002AD1C->current.report[4];
            D_0002AD1C->current.axes[3] = D_0002AD1C->current.report[5];
        }
        if ((buttons_hi | buttons_lo) != 0)
            func_002250();

        changed = D_0002AD1C->current.buttons ^ D_0002AD1C->previous.buttons;
        D_0002AD1C->pressed = changed & D_0002AD1C->current.buttons;
        D_0002AD1C->released = changed & D_0002AD1C->previous.buttons;
        D_0002AD1C->held = D_0002AD1C->previous.buttons & D_0002AD1C->current.buttons;
        D_0002AD1C->idle = ~(D_0002AD1C->current.buttons | D_0002AD1C->previous.buttons);

        D_0002AD1C->current.axis_values[0] = func_005768(D_0002AD1C->current.axes[0]);
        D_0002AD1C->current.axis_values[1] = func_005768(D_0002AD1C->current.axes[1]);
        D_0002AD1C->current.axis_values[2] = func_005768(D_0002AD1C->current.axes[2]);
        D_0002AD1C->current.axis_values[3] = func_005768(D_0002AD1C->current.axes[3]);

        if ((D_0002AD1C->axis_mapping & 0x3110) != 0 || D_0002AD1C->axis_override) {
            float right_x = D_0002AD1C->current.axis_values[2];
            if ((right_x != 0.0f || D_0002AD1C->current.axis_values[3] != 0.0f)
                && fabsf(D_0002AD1C->current.axis_values[0]) <= 0.00001f
                && fabsf(D_0002AD1C->current.axis_values[1]) <= 0.00001f) {
                D_0002AD1C->current.axis_values[0] = right_x;
                D_0002AD1C->current.axis_values[1] = D_0002AD1C->current.axis_values[3];
                D_0002AD1C->current.axes[0] = D_0002AD1C->current.axes[2];
                D_0002AD1C->current.axes[1] = D_0002AD1C->current.axes[3];
                D_0002AD1C->current.axis_values[2] = 0.0f;
                D_0002AD1C->current.axis_values[3] = 0.0f;
                D_0002AD1C->current.axes[2] = 0;
                D_0002AD1C->current.axes[3] = 0;
            }
        }

        D_0002AD1C->axis_override = 0;
        left_direction = func_0055B0(D_0002AD1C->current.axis_values[0],
                                    D_0002AD1C->current.axis_values[1]);
        right_direction = func_0055B0(D_0002AD1C->current.axis_values[2],
                                     D_0002AD1C->current.axis_values[3]);
        if ((left_direction | right_direction) != 0)
            func_002250();
        D_0002AD1C->stick_pressed = left_direction & ~D_0002AD1C->stick_direction;
        D_0002AD1C->stick_direction |= left_direction;
        D_0002AD1C->stick_direction &= left_direction;
        D_0002AD1C->last_frame = D_0002AD1C->current.frame;
        if (D_0002AD1C->repeat_timer == 0)
            D_0002AD1C->repeat_event = 0xFFFFFFFF;
        else
            --D_0002AD1C->repeat_timer;
    }
    func_005590(0);
}
