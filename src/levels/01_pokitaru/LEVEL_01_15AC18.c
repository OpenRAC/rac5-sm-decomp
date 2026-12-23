/* RAC5 role
 * Symbol: func_15AC18
 * Name: UpdateCrabDelay
 * Kind: descriptive
 * Subsystem: Enemies / Crab
 * Confidence: medium
 * Behavior: Runs a crab state that lasts for a counted number of frames. The
 *   counter in its record goes down by one per frame. When func_15C8F0 finds
 *   the player inside its volume the crab enters state 11 at once; otherwise,
 *   when the counter has ended, it enters state 17 when it stands inside the
 *   volume of its settings, else state 15.
 * Evidence: func_01A2A0 reads the position of the player, func_084708 tests
 *   a point against a volume and func_15C260 changes the state of the crab.
 *   LEVEL_01:0x159C50, the update of the crab, calls it with the object only.
 *   What the entered states do is not described here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15AC18; one complete USA placement
 */

/* LEVEL_01.REL:0x15AC18 */
extern void func_01A2A0(void *a0);
extern int func_15C8F0(char *a0);
struct TriggerVolume;
extern int func_084708(const struct TriggerVolume *volume, const float *point);
extern void func_15C260(void *object, unsigned char old_state, unsigned char new_state);

void func_15AC18(char *a0)
{
    char *s0;
    char *s1;
    char *s2;
    int buf[4];
    int r;

    s0 = a0;
    s1 = *(char **)(a0 + 0x58);
    s2 = *(char **)(a0 + 0x54);
    *(int *)(s1 + 0x60) = *(int *)(s1 + 0x60) - 1;
    func_01A2A0(buf);
    r = func_15C8F0(s0);
    if (r != 0) {
        func_15C260(s0, *(unsigned char *)(s0 + 0x45), 0xB);
    } else if (*(int *)(s1 + 0x60) <= 0) {
        r = func_084708((const struct TriggerVolume *)(*(void **)(s2 + 0x2C)), (const float *)(s0 + 0x30));
        if (r != 0) {
            func_15C260(s0, *(unsigned char *)(s0 + 0x45), 0x11);
        } else {
            func_15C260(s0, *(unsigned char *)(s0 + 0x45), 0xF);
        }
    }
}
