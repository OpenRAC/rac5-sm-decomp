/* RAC5 role
 * Symbol: func_0A7F48
 * Name: ShowTimedMessage
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Optionally requests localized audio, then looks up the requested text.
 *   Queues the message with duration 75 only if the lookup succeeds.
 * Evidence: func_18D4A0 builds the language path and func_0B8F90 receives the string
 *   from func_1324B0.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A8B98
 */
extern void func_15A7B0(void *);
extern char *func_10F330(void *);
extern void func_0A7FD0(int index, char *name, int flag, int value);

void func_0A7F48(int first, void *enabled, void *third){ char *result;
 if (enabled != 0) func_15A7B0(enabled);
 result = func_10F330(third);
 if (result != 0) func_0A7FD0(first, result, 0, 0x4b); }
