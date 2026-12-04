/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_002056B0[];
extern int D_002056B8[];
extern void (*D_003319A0[])(int, struct Slot_0B56C0 *);

void func_0B6B40(int player_index)
{
    D_002056B0[player_index] = 0;
    D_002056B8[player_index] = 0;
    D_003319A0[player_index] = 0;
}
