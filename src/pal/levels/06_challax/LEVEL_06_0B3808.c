/* RAC5 role
 * Symbol: func_0B3808
 * Name: ShowTimedMessage
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Optionally requests localized audio, then looks up the requested text.
 *   Queues the message with duration 75 only if the lookup succeeds.
 * Evidence: func_18D4A0 builds the language path and func_0B8F90 receives the string
 *   from func_1324B0.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B44B0
 */
extern void func_17BF60(void *);
extern char *func_128B80(void *);
extern void func_0B3890(int index, char *name, int flag, int value);

void func_0B3808(int first, void *enabled, void *third){ char *result;
 if (enabled != 0) func_17BF60(enabled);
 result = func_128B80(third);
 if (result != 0) func_0B3890(first, result, 0, 0x4b); }
