/* RAC5 role
 * Symbol: func_0BCD08
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0BCB58 advances the fade. func_0BCDF0 uses D_00215E58 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BD9C0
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

extern Slot D_00215D78[];
extern float D_00215E58[];
extern Game *D_0020D12C;

extern void func_0BCB58(Slot *slot);
extern int func_0282B8(void);
extern void func_0BC7F0(int index, int value);

void func_0BCD08(int index)
{
    Slot *s;

    s = &D_00215D78[index];
    func_0BCB58(s);
    s->w0 = s->wC;
    D_00215E58[index] -= 0.2f;
    if (D_00215E58[index] < 0.0f) {
        D_00215E58[index] = 0.0f;
    }
    if ((unsigned int)func_0282B8() < 2) {
        return;
    }
    switch (D_0020D12C->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0BC7F0(index, 0x4B);
        break;
    }
}
