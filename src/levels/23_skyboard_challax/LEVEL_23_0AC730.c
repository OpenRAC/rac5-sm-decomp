/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001CFAB0[];
extern int D_001CFAB8[];
extern void (*D_002F99E0[])(int, struct Slot_0B56C0 *);

void func_0AC730(int player_index)
{
    D_001CFAB0[player_index] = 0;
    D_001CFAB8[player_index] = 0;
    D_002F99E0[player_index] = 0;
}
