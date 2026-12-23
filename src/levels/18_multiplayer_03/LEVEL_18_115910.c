/* RAC5 role
 * Symbol: func_115910
 * Name: StartFixedCamera
 * Kind: descriptive
 * Subsystem: Multiplayer / Camera
 * Confidence: high
 * Behavior: Switches the camera of one player to the fixed view: selects the
 *   camera of the player and installs the callback with the record of that
 *   player in slot 0.
 * Evidence: func_000BF0 selects the camera record by its number, func_000CF0
 *   stores a callback with its data in a slot, and func_115820 copies the
 *   matrix of the player camera into the record and returns the fixed view.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x115910; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x115910 */
typedef struct {
    char data[0x58];
} Rec;

extern Rec D_002DFEF8[];
extern void func_000BF0(int);
extern void func_000CF0(int, void *(*)(float *horizontal, float *vertical, int slot, Rec *record), Rec *);
extern void *func_115820(float *horizontal, float *vertical, int slot, Rec *record);

void func_115910(int slot)
{
    func_000BF0(slot);
    func_000CF0(0, func_115820, &D_002DFEF8[slot]);
}
