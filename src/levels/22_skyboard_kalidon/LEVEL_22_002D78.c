/* RAC5 role
 * Symbol: func_002D78
 * Name: Camera_UpdateCallback
 * Kind: descriptive
 * Subsystem: Camera / Manager
 * Confidence: high
 * Behavior: Selects the camera record and a second record of the same index,
 *   then runs the per-frame camera update. The index is the fourth argument;
 *   the first three are not used. Returns what the update returns, the current
 *   camera record.
 * Evidence: LEVEL_01:002C50, the camera reset, stores a pointer to this body
 *   together with its index in the camera manager. func_001610 sets the
 *   current camera pointer from the index, func_002B98 runs the camera update
 *   steps. What the record chosen by func_079270 holds is not established
 *   here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x002D78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x002D78 */
typedef struct Camera Camera;

extern void func_001610(int index);
extern void func_079270(int index);
extern Camera *func_002B98(void);

Camera *func_002D78(void *a, void *b, int c, int index)
{
    func_001610(index);
    func_079270(index);
    return func_002B98();
}
