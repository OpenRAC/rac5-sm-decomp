/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001AA730[];
extern int D_001AA738[];
extern void (*D_002764E0[])(int, struct Slot_0B56C0 *);

void func_0A4948(int player_index)
{
    D_001AA730[player_index] = 0;
    D_001AA738[player_index] = 0;
    D_002764E0[player_index] = 0;
}
