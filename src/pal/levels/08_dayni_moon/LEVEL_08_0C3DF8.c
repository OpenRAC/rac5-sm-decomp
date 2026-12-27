/* RAC5 role
 * Symbol: func_0C3DF8
 * Name: ShowTimedMessage
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Optionally requests localized audio, then looks up the requested text.
 *   Queues the message with duration 75 only if the lookup succeeds.
 * Evidence: func_18D4A0 builds the language path and func_0B8F90 receives the string
 *   from func_1324B0.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C4AB0
 */
extern void func_1AD620(void *);
extern char *func_1439E8(void *);
extern void func_0C3E80(int index, char *name, int flag, int value);

void func_0C3DF8(int first, void *enabled, void *third){ char *result;
 if (enabled != 0) func_1AD620(enabled);
 result = func_1439E8(third);
 if (result != 0) func_0C3E80(first, result, 0, 0x4b); }
