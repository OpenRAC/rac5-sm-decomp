/* RAC5 role
 * Symbol: func_19A198
 * Name: UpdateTreehouseMovieViewer
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Shows the movie prompt 0x1730 inside the viewer's trigger and requests
 *   playback of the selected movie when accepted.
 * Evidence: TreehouseMovieViewer.update tests the player position with func_07E278.
 *   Answer 1 passes the object's selection byte and level 24 to func_0244A0.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x19B5B0
 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_24:0x19B5B0 -- looks the object's resource up in the table at +0x30; when found, queues the effect sound, and once the sound call reports success fires the effect request with the object's byte (+0x45). */
extern char D_00201040[];

struct TriggerVolume;
extern int func_07E278(const struct TriggerVolume *volume, const float *point);
extern int func_127FB0(int id);
extern void func_0AED38(void *arg0, void *arg1, void *arg2, void *arg3);
extern int func_0AE8C8(void);
extern void func_0244A0(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3);

void func_19A198(char *object)
{
    char *table;

    table = D_00201040;
    if (func_07E278((const struct TriggerVolume *)(**(int **)(object + 0x54)), (const float *)(table + 0x30)) != 0) {
        func_0AED38((void *)1, (void *)func_127FB0(0x1730), 0, 0);
        if (func_0AE8C8() == 1) {
            func_0244A0(0x18, *(unsigned char *)(object + 0x45), 0, 0, 0, 0, -1, 0);
        }
    }
}
