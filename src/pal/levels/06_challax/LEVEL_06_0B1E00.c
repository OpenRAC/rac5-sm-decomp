/* RAC5 role
 * Symbol: func_0B1E00
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0B1C50 advances the fade. func_0B1EE8 uses D_001EB898 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B2AA8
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

extern Slot D_001EB7B8[];
extern float D_001EB898[];
extern Game *D_001E2EAC;

extern void func_0B1C50(Slot *slot);
extern int func_026C00(void);
extern void func_0B18B8(int index, int value);

void func_0B1E00(int index)
{
    Slot *s;

    s = &D_001EB7B8[index];
    func_0B1C50(s);
    s->w0 = s->wC;
    D_001EB898[index] -= 0.2f;
    if (D_001EB898[index] < 0.0f) {
        D_001EB898[index] = 0.0f;
    }
    if ((unsigned int)func_026C00() < 2) {
        return;
    }
    switch (D_001E2EAC->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0B18B8(index, 0x4B);
        break;
    }
}
