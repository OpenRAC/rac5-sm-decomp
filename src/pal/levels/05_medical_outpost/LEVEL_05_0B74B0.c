/* RAC5 role
 * Symbol: func_0B74B0
 * Name: ShowTimedMessage
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Optionally requests localized audio, then looks up the requested text.
 *   Queues the message with duration 75 only if the lookup succeeds.
 * Evidence: func_18D4A0 builds the language path and func_0B8F90 receives the string
 *   from func_1324B0.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B8158
 */
extern void func_17B930(void *);
extern char *func_12DE28(void *);
extern void func_0B7538(int index, char *name, int flag, int value);

void func_0B74B0(int first, void *enabled, void *third){ char *result;
 if (enabled != 0) func_17B930(enabled);
 result = func_12DE28(third);
 if (result != 0) func_0B7538(first, result, 0, 0x4b); }
