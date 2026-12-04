/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001EBA30[];
extern int D_001EBA38[];
extern void (*D_00314460[])(int, struct Slot_0B56C0 *);

void func_0B3F10(int player_index)
{
    D_001EBA30[player_index] = 0;
    D_001EBA38[player_index] = 0;
    D_00314460[player_index] = 0;
}
