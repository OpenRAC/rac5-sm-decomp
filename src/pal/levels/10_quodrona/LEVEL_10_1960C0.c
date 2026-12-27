/* RAC5 role
 * Symbol: func_1960C0
 * Name: TriggerMovieOnce
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Starts a movie on a trigger hit or an explicit flag. Repeat visits take a
 *   black fade with two intervals of 38 instead of replaying the movie.
 * Evidence: The movie index selects a persistent seen flag. Both the playback callback
 *   and the repeat path use func_196218.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x197570
 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_10:0x197570 -- per-frame state machine: state 0 moves to 1 when a flag bit is set or func_084D08 accepts the record's linked word, state 1 claims the object's slot in the global byte table (state 2, registering the effect through func_026088) or, when taken, goes to state 3; state 3 draws through func_0A7118/func_0A7150 and runs func_196218 on success, state 4 runs it directly. */
typedef struct {
    int w0;
    int w4;
} Rec;

typedef struct O {
    char pad00[0x45];
    unsigned char b45;
    unsigned char state;
    char pad47[0x54 - 0x47];
    Rec *rec;
    char pad58[0x64 - 0x58];
    unsigned int flags;
} O;

extern unsigned char D_0023E540[];
extern unsigned char D_003A0268[];
struct TriggerVolume;
extern int func_084D08(const struct TriggerVolume *volume, const float *point);
extern void func_026088(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6);
extern void func_0A7118(int a, int b, int c, int d, int e, int f);
extern int func_0A7150(int a);
extern void func_196218(void *context);

void func_1960C0(O *o)
{
    Rec *rec;
    unsigned char *g;
    unsigned char *q;
    int v;
    int next;

    rec = o->rec;
    if (o->state == 2)
        return;
    g = D_0023E540;
    q = g + 0x30;
    if (o->state == 0) {
        if ((o->flags & 0x200000) != 0 || ((v = rec->w4) != 0 && func_084D08((const struct TriggerVolume *)v, (const float *)q) != 0))
            o->state = 1;
    }
    if (o->state == 1) {
        if (D_003A0268[o->b45] == 0) {
            D_003A0268[o->b45] = 1;
            func_026088(o->b45, 1, func_196218, 0, o, -1, 1);
            next = 2;
        } else {
            next = 3;
        }
        o->state = next;
    }
    if (o->state == 3) {
        func_0A7118(0, 0xFF000000, 0x26, 0x26, 2, 1);
        if (func_0A7150(0) != 0)
            func_196218(o);
    } else if (o->state == 4) {
        func_196218(o);
    }
}
