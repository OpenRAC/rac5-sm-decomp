/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_00211670[];
extern int D_00211678[];
extern void (*D_0033FAA0[])(int, struct Slot_0B56C0 *);

void func_0BC278(int player_index)
{
    D_00211670[player_index] = 0;
    D_00211678[player_index] = 0;
    D_0033FAA0[player_index] = 0;
}
