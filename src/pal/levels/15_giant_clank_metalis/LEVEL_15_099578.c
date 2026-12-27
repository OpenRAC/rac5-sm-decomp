/* RAC5 role
 * Symbol: func_099578
 * Name: ShowTimedMessage
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Optionally requests localized audio, then looks up the requested text.
 *   Queues the message with duration 75 only if the lookup succeeds.
 * Evidence: func_18D4A0 builds the language path and func_0B8F90 receives the string
 *   from func_1324B0.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x09A180
 */
extern void func_13ABD8(void *);
extern char *func_0F1378(void *);
extern void func_099600(int index, char *name, int flag, int value);

void func_099578(int first, void *enabled, void *third){ char *result;
 if (enabled != 0) func_13ABD8(enabled);
 result = func_0F1378(third);
 if (result != 0) func_099600(first, result, 0, 0x4b); }
