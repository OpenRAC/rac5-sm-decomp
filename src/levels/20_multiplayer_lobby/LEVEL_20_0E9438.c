/* RAC5 role
 * Symbol: func_0E9438
 * Name: StartFixedCamera
 * Kind: descriptive
 * Subsystem: Multiplayer / Camera
 * Confidence: high
 * Behavior: Switches the camera of one player to the fixed view: selects the
 *   camera of the player and installs the callback with the record of that
 *   player in slot 0.
 * Evidence: func_000BD8 selects the camera record by its number, func_000CB0
 *   stores a callback with its data in a slot, and func_0E9348 copies the
 *   matrix of the player camera into the record and returns the fixed view.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E9438; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E9438 */
typedef struct {
    char data[0x58];
} Rec;

extern Rec D_002030D0[];
extern void func_000BD8(int);
extern void func_000CB0(int, void *(*)(float *horizontal, float *vertical, int slot, Rec *record), Rec *);
extern void *func_0E9348(float *horizontal, float *vertical, int slot, Rec *record);

void func_0E9438(int slot)
{
    func_000BD8(slot);
    func_000CB0(0, func_0E9348, &D_002030D0[slot]);
}
