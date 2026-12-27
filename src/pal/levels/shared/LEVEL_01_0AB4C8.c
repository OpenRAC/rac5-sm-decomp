/* RAC5 role
 * Symbol: func_0AB4C8
 * Name: ResetTextScroll
 * Kind: descriptive
 * Subsystem: Text / Text box
 * Confidence: high
 * Behavior: Restart a text box with a 50-tick delay before scrolling and a 25-tick pause
 *   at the end. Request a reset and stop the current scroll.
 * Evidence: func_00DC30 initializes the box here. DrawTextBox counts down scrollDelay and
 *   endDelay and calls this again after the last line leaves.
 * Scope: SCES_550.19, FRONTEND.REL + 0x00E650
 */
typedef struct Obj {
    char pad00[0x3C];
    int f3C;
    int f40;
    char pad44[4];
    char b48;
    char b49;
} Obj;

void func_0AB4C8(Obj *o)
{
    o->b48 = 1;
    o->f3C = 50;
    o->b49 = 0;
    o->f40 = 25;
}
