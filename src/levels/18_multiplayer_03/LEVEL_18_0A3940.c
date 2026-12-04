/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001ABBB0[];
extern int D_001ABBB8[];
extern void (*D_00276860[])(int, struct Slot_0B56C0 *);

void func_0A3940(int player_index)
{
    D_001ABBB0[player_index] = 0;
    D_001ABBB8[player_index] = 0;
    D_00276860[player_index] = 0;
}
