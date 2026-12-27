/* RAC5 role
 * Symbol: func_0B0D90
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0B0BE0 advances the fade. func_0B0E78 uses D_001CD618 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B19E8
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

extern Slot D_001CD538[];
extern float D_001CD618[];
extern Game *D_001C4C2C;

extern void func_0B0BE0(Slot *slot);
extern int func_025DD8(void);
extern void func_0B0878(int index, int value);

void func_0B0D90(int index)
{
    Slot *s;

    s = &D_001CD538[index];
    func_0B0BE0(s);
    s->w0 = s->wC;
    D_001CD618[index] -= 0.2f;
    if (D_001CD618[index] < 0.0f) {
        D_001CD618[index] = 0.0f;
    }
    if ((unsigned int)func_025DD8() < 2) {
        return;
    }
    switch (D_001C4C2C->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0B0878(index, 0x4B);
        break;
    }
}
