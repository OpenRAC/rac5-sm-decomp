/* RAC5 role
 * Symbol: func_092498
 * Name: ShowTimedMessage
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Optionally requests localized audio, then looks up the requested text.
 *   Queues the message with duration 75 only if the lookup succeeds.
 * Evidence: func_0F7AA0 builds the language path and func_092500 receives the string
 *   from func_0E2118.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x093078
 */
extern void func_0F7AA0(void *);
extern char *func_0E2118(void *);
extern void func_092500(int index, char *name, int flag, int value);

void func_092498(int first, void *enabled, void *third){ char *result;
 if (enabled != 0) func_0F7AA0(enabled);
 result = func_0E2118(third);
 if (result != 0) func_092500(first, result, 0, 0x4b); }
