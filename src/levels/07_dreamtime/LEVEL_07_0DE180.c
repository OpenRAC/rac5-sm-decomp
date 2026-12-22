/* RAC5 role
 * Symbol: func_0DE180
 * Name: StartViewerEffect
 * Kind: inferred
 * Subsystem: Particles / Viewer effect
 * Confidence: low
 * Behavior: Prepares an effect request for a kind and a viewer index, marks
 *   it with bit 0 of its flag byte and looks up or creates the effect record.
 *   When a record is available it starts the effect on it with the optional
 *   position, the color, three float settings, a mode, a mask and a flag byte.
 *   Returns nothing.
 * Evidence: func_0DDFA8 builds the request from a table indexed by the
 *   viewer, func_098AE8 finds or creates the cached record and returns -1 on
 *   failure, and func_0DE050 fills the new effect; callers pass a slot mask or
 *   all ones and small durations. What the effect looks like is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0DE180; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0DE180 */
typedef struct {
    unsigned int word0;
    unsigned int word4;
    unsigned char kind;
    unsigned char slot;
    unsigned char flags;
    unsigned char pad;
    unsigned int word12;
} Request;

extern void func_0DDFA8(Request *record, int kind, int index);
extern int func_098AE8(Request *request);
extern void func_0DE050(int owner, float *position, float scale, unsigned int color, float amount, float time, int mode, int mask, int flags);

void func_0DE180(float scale, float amount, float time, int kind, float *position, unsigned int color, int mode, int index, int mask, int flags)
{
    Request request;
    int handle;

    func_0DDFA8(&request, kind, index);
    request.flags |= 1;
    handle = func_098AE8(&request);
    if (handle != -1) {
        func_0DE050(handle, position, scale, color, amount, time, mode, mask, flags);
    }
}
