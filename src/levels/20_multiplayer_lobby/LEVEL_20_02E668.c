/* RAC5 role
 * Symbol: func_02E668
 * Name: UpdateActorControls
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: medium
 * Behavior: Refreshes the control state of an actor for one step. An
 *   attached controller callback replaces the pad when present; otherwise the
 *   function clears the previous state, selects pad 2 or 16, reads its buttons
 *   and four stick bytes, computes the movement vector and its strength, and
 *   stores the four stick axes and the pad number. When the actor's input is
 *   locked the button word is left at zero. It then runs three update steps.
 * Evidence: func_067028 returns the pad record, func_067138 the pressed
 *   buttons, func_067420 and func_067460 the first and third stick bytes, and
 *   func_02D9E8 converts a stick byte to an axis value. The controller update
 *   (LEVEL_01:0x0876B8), which fills the record, stores the left stick in the
 *   bytes 8 and 9 and the right one in 10 and 11. What the three final steps
 *   func_02E1C0, func_037130 and func_041110 do in detail is not covered here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x02E668; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x02E668 */
typedef struct V4 {
    int x;
    int y;
    int z;
    int w;
} V4;

typedef struct Pad {
    char pad00[4];
    int buttons;
    unsigned char left_x;
    unsigned char left_y;
    unsigned char right_x;
    unsigned char right_y;
} Pad;

struct Obj;

typedef struct Control {
    char pad00[0x10];
    void (*update)(struct Obj *);
} Control;

typedef struct Obj {
    char pad00[0xC0];
    V4 move;
    float strength;
    int buttons;
    int pressed;
    float axis_0;
    float axis_1;
    float axis_2;
    float axis_3;
    int pad_index;
    int locked;
    char padF4[0xDD4 - 0xF4];
    Control *control;
} Obj;

extern void func_032060(Obj *o);
extern int func_066FF8(void);
extern Pad *func_067028(int mask);
extern int func_067138(int mask);
extern unsigned int func_067420(Pad *pad);
extern unsigned int func_067460(Pad *pad);
extern float func_03E0A8(Obj *o, V4 *move, long x, long y, int buttons, int pressed);
extern float func_02D9E8(long value);
extern void func_02E1C0(float dt, Obj *o);
extern void func_037130(Obj *o);
extern void func_041110(Obj *o);

void func_02E668(Obj *obj, float dt)
{
    V4 *move;
    Pad *pad;
    int mode;
    int port;
    int x0;
    int y0;
    int x1;
    int y1;

    func_032060(obj);
    if (obj->control != 0 && obj->control->update != 0) {
        obj->control->update(obj);
        if (obj->locked != 0) {
            obj->buttons = 0;
        }
    } else {
        move = &obj->move;
        move->x = 0;
        move->y = 0;
        move->z = 0;
        move->w = 0;
        obj->strength = 0;
        obj->buttons = 0;
        obj->pressed = 0;
        obj->axis_0 = 0;
        obj->axis_1 = 0;
        obj->axis_2 = 0;
        obj->axis_3 = 0;
        obj->pad_index = 0;
        port = func_066FF8();
        if (port == 2 || port == 0x10) {
            mode = port;
        } else {
            mode = 2;
        }
        pad = func_067028(mode);
        obj->pressed = func_067138(mode);
        x0 = func_067420(pad);
        y0 = pad->left_y;
        x1 = func_067460(pad);
        y1 = pad->right_y;
        obj->strength = func_03E0A8(obj, &obj->move, x0, y0, pad->buttons, obj->pressed);
        if (obj->locked == 0) {
            obj->buttons = pad->buttons;
        }
        obj->axis_0 = func_02D9E8(x0);
        obj->axis_1 = func_02D9E8(y0);
        obj->axis_2 = func_02D9E8(x1);
        obj->axis_3 = func_02D9E8(y1);
        obj->pad_index = mode;
    }
    func_02E1C0(dt, obj);
    func_037130(obj);
    func_041110(obj);
}
