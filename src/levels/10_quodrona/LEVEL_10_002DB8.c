/* RAC5 role
 * Symbol: func_002DB8
 * Name: Camera_UpdateCallback
 * Kind: descriptive
 * Subsystem: Camera / Manager
 * Confidence: high
 * Behavior: Selects the camera record and a second record of the same index,
 *   then runs the per-frame camera update. The index is the fourth argument;
 *   the first three are not used. Returns what the update returns, the current
 *   camera record.
 * Evidence: LEVEL_01:002C50, the camera reset, stores a pointer to this body
 *   together with its index in the camera manager. func_001650 sets the
 *   current camera pointer from the index, func_002BD8 runs the camera update
 *   steps. What the record chosen by func_0881C0 holds is not established
 *   here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x002DB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x002DB8 */
typedef struct Camera Camera;

extern void func_001650(int index);
extern void func_0881C0(int index);
extern Camera *func_002BD8(void);

Camera *func_002DB8(void *a, void *b, int c, int index)
{
    func_001650(index);
    func_0881C0(index);
    return func_002BD8();
}
