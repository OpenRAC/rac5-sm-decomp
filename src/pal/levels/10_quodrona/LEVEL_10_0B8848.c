/* RAC5 role
 * Symbol: func_0B8848
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0B8698 advances the fade. func_0B8930 uses D_00205998 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B9500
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

extern Slot D_002058B8[];
extern float D_00205998[];
extern Game *D_001FCFAC;

extern void func_0B8698(Slot *slot);
extern int func_027F58(void);
extern void func_0B8268(int index, int value);

void func_0B8848(int index)
{
    Slot *s;

    s = &D_002058B8[index];
    func_0B8698(s);
    s->w0 = s->wC;
    D_00205998[index] -= 0.2f;
    if (D_00205998[index] < 0.0f) {
        D_00205998[index] = 0.0f;
    }
    if ((unsigned int)func_027F58() < 2) {
        return;
    }
    switch (D_001FCFAC->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0B8268(index, 0x4B);
        break;
    }
}
