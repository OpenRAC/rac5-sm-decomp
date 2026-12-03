/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_002109B0[];
extern int D_002109B8[];
extern void (*D_0033DEA0[])(int, struct Slot_0B56C0 *);

void func_0B79C8(int player_index)
{
    D_002109B0[player_index] = 0;
    D_002109B8[player_index] = 0;
    D_0033DEA0[player_index] = 0;
}
