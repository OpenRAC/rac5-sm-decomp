/* RAC5 role
 * Symbol: func_041498
 * Name: UpdateMoveFromStick
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: high
 * Behavior: Turns two stick bytes and the button word into the movement of
 *   an actor. Unless the state is 0x48, held direction buttons replace the
 *   stick axes, flag bit 52 is set while a button of the mask 0xC00 is held or
 *   the input mode is 2, and otherwise a stick axis above 0.01 clears it. The
 *   bit is also cleared when func_030520 returns 0 or the state is 1.
 *   func_041200 then writes the movement vector and its value is returned. The
 *   last argument is not read.
 * Evidence: func_030580 converts a stick byte to an axis value, func_0814F8
 *   and func_081530 test the left and right buttons, and func_041200 projects
 *   the axes on the ground plane and returns the length. The caller stores the
 *   result as the strength of the movement. The byte at 0x392 is cleared when
 *   flag bit 52 becomes set; its use is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x041498; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x041498 */
typedef struct {
    char pad0[0x24];
    int mode;
} Input;

typedef struct {
    char pad0[0x100];
    short state;
    char pad102[0x392 - 0x102];
    char b392;
    char pad393[0x960 - 0x393];
    unsigned long long flags;
} Obj;

extern Input *D_001C4C2C;
extern float fabsf(float);

extern float func_030580(long);
extern int func_0814F8(int);
extern int func_081530(int);
extern long long func_030520(Obj *);
extern float func_041200(Obj *, float *, float, float);

float func_041498(Obj *obj, float *move, long a2, long a3, int in, int unused)
{
    float x, y;
    unsigned long long was;
    int m;
    unsigned long long now;

    x = func_030580(a2);
    y = func_030580(a3);
    was = (obj->flags >> 52) & 1;
    if (obj->state != 0x48) {
        if (func_0814F8(in))
            x = 1.0f;
        else if (func_081530(in))
            x = -1.0f;
        if (in & 0x10)
            y = 1.0f;
        else if (in & 0x40)
            y = -1.0f;
        m = D_001C4C2C->mode == 2;
        if ((in & 0xC00) != 0 || m) {
            obj->flags |= 1ULL << 52;
        } else if (fabsf(x) > 0.01f || fabsf(y) > 0.01f) {
            obj->flags &= ~(1ULL << 52);
        }
    }
    if (func_030520(obj) == 0 || obj->state == 1)
        obj->flags &= ~(1ULL << 52);
    if (was == 0) {
        now = (obj->flags >> 52) & 1;
        if (now)
            obj->b392 = 0;
    }
    return func_041200(obj, move, x, y);
}
