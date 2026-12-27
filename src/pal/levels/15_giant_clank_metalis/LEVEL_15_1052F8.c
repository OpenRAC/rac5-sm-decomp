/* RAC5 role
 * Symbol: func_1052F8
 * Name: InitLauncherSlot
 * Kind: descriptive
 * Subsystem: Moby / Launcher state
 * Confidence: high
 * Behavior: Starts the selected launcher slot at -1/25 second and saves its configuration
 *   and tag. Limits the sample count to the grid area and optionally clamps the end
 *   index.
 * Evidence: BeginLaunchState and UpdatePresetLauncher pass the slot. func_104BF8 receives
 *   the start and the end derived from width times height.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x106528
 */
typedef struct Config Config;
typedef struct { int w; int h; } Dims;
struct Config { int pad0; Dims *dims; };
typedef struct Sample { Config *config; float value; void *first; void *second; } Sample;
typedef struct { Sample sample; int tag; } Entry;
typedef struct { int pad0; float t; } Timer;
typedef struct Owner {
    char pad_000[0x3F8];
    Timer timers[2];
    Entry entries[2];
} Owner;

extern void func_104BF8(Sample *sample, Config *config, void *first, void *second);

void func_1052F8(Owner *s, int slot, Config *b, int c, int d, int e, int f)
{
    int m;
    int r;

    s->timers[slot].t = -(1.0f / 25.0f);
    s->entries[slot].sample.config = b;
    s->entries[slot].tag = f;
    m = b->dims->w * b->dims->h;
    if (d > 0) {
        r = c + (d >= m ? m : d);
    } else {
        r = c + m;
    }
    if (e == 0) {
        if (r >= m) {
            r = m;
        }
    }
    func_104BF8(&s->entries[slot].sample, b, (void *)c, (void *)r);
}
