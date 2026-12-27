/* RAC5 role
 * Symbol: func_0B72E8
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0B7138 advances the fade. func_0B73D0 uses D_00215018 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B7FA0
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

extern Slot D_00214F38[];
extern float D_00215018[];
extern Game *D_0020C62C;

extern void func_0B7138(Slot *slot);
extern int func_028530(void);
extern void func_0B6DD0(int index, int value);

void func_0B72E8(int index)
{
    Slot *s;

    s = &D_00214F38[index];
    func_0B7138(s);
    s->w0 = s->wC;
    D_00215018[index] -= 0.2f;
    if (D_00215018[index] < 0.0f) {
        D_00215018[index] = 0.0f;
    }
    if ((unsigned int)func_028530() < 2) {
        return;
    }
    switch (D_0020C62C->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0B6DD0(index, 0x4B);
        break;
    }
}
