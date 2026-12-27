/* RAC5 role
 * Symbol: func_0A6F20
 * Name: ShowTimedMessage
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Optionally requests localized audio, then looks up the requested text.
 *   Queues the message with duration 75 only if the lookup succeeds.
 * Evidence: func_18D4A0 builds the language path and func_0B8F90 receives the string
 *   from func_1324B0.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A7B70
 */
extern void func_1590B8(void *);
extern char *func_10DFE0(void *);
extern void func_0A6FA8(int index, char *name, int flag, int value);

void func_0A6F20(int first, void *enabled, void *third){ char *result;
 if (enabled != 0) func_1590B8(enabled);
 result = func_10DFE0(third);
 if (result != 0) func_0A6FA8(first, result, 0, 0x4b); }
