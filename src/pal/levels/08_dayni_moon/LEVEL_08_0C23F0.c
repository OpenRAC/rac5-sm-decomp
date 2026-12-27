/* RAC5 role
 * Symbol: func_0C23F0
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0C2240 advances the fade. func_0C24D8 uses D_00245858 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C30A8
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

extern Slot D_00245778[];
extern float D_00245858[];
extern Game *D_0023CB2C;

extern void func_0C2240(Slot *slot);
extern int func_028C78(void);
extern void func_0C1ED8(int index, int value);

void func_0C23F0(int index)
{
    Slot *s;

    s = &D_00245778[index];
    func_0C2240(s);
    s->w0 = s->wC;
    D_00245858[index] -= 0.2f;
    if (D_00245858[index] < 0.0f) {
        D_00245858[index] = 0.0f;
    }
    if ((unsigned int)func_028C78() < 2) {
        return;
    }
    switch (D_0023CB2C->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0C1ED8(index, 0x4B);
        break;
    }
}
