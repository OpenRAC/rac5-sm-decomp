/* RAC5 role
 * Symbol: func_097BA0
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0979F0 advances the fade. func_097C88 uses D_00151618 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0987A8
 */
typedef struct {
    int w0;
    char pad04[0x0C - 0x04];
    int wC;
    char pad10[0x38 - 0x10];
} Slot;

typedef struct {
    char pad00[0x1C6C];
    int state;
} Game;

extern Slot D_00151538[];
extern float D_00151618[];
extern Game *D_00148C2C;

extern void func_0979F0(Slot *slot);
extern int func_022458(void);
extern void func_0974F8(int index, int value);

void func_097BA0(int index)
{
    Slot *s;

    s = &D_00151538[index];
    func_0979F0(s);
    s->w0 = s->wC;
    D_00151618[index] -= 0.2f;
    if (D_00151618[index] < 0.0f) {
        D_00151618[index] = 0.0f;
    }
    if ((unsigned int)func_022458() < 2) {
        return;
    }
    switch (D_00148C2C->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0974F8(index, 0x4B);
        break;
    }
}
