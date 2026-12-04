/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_00245570[];
extern int D_00245578[];
extern void (*D_00377820[])(int, struct Slot_0B56C0 *);

void func_0C0858(int player_index)
{
    D_00245570[player_index] = 0;
    D_00245578[player_index] = 0;
    D_00377820[player_index] = 0;
}
