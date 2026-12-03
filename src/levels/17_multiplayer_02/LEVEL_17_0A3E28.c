/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_0019DD30[];
extern int D_0019DD38[];
extern void (*D_002677E0[])(int, struct Slot_0B56C0 *);

void func_0A3E28(int player_index)
{
    D_0019DD30[player_index] = 0;
    D_0019DD38[player_index] = 0;
    D_002677E0[player_index] = 0;
}
