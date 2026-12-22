/* RAC5 role
 * Symbol: func_159CC8
 * Name: HandleObjectMessage
 * Kind: inferred
 * Subsystem: Multiplayer / Objects
 * Confidence: medium
 * Behavior: Message handler of an object. Messages 6 and 7 set or clear a
 *   mark of the object with func_0154A0 and return 0. Message 10 shuts the
 *   object down and returns 3. Every other message returns 0.
 * Evidence: func_0154A0 sets or clears one bit of the object and mirrors it
 *   into its flags, and func_06F9A8 shuts an object down. The names of the
 *   messages are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x159CC8; one complete USA placement
 */

/* LEVEL_19.REL:0x159CC8 */
extern void func_0154A0(void *o, int flag, void *source, unsigned char index);
extern void func_06F9A8(void *o, int a);

int func_159CC8(void *o, int event)
{
    if (event == 6) {
        func_0154A0(o, 1, 0, 0);
    } else if (event == 7) {
        func_0154A0(o, 0, 0, 0);
    } else if (event == 10) {
        func_06F9A8(o, 1);
        return 3;
    }
    return 0;
}
