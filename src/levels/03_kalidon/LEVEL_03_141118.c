/* RAC5 role
 * Symbol: func_141118
 * Name: UpdateStageMovieTerminal
 * Kind: descriptive
 * Subsystem: Menus / Stage movies
 * Confidence: medium
 * Behavior: Per-frame update of a terminal object. It first finishes the
 *   opening move when one is running and stops unless the point returned by
 *   func_01A0E0 is inside its volume. For stages 3 and 0x17 it starts the
 *   first or second stage movie when its progress bit is not set, records
 *   which one is active, and clears the active flag after completion. When
 *   nothing starts it shows the prompt and, when pad bit 0x1000 is pressed,
 *   sends the terminal to mode 2.
 * Evidence: func_026688 and func_026750 start a movie with func_1415D0 as
 *   completion callback, which sets the finished flag and two progress bits
 *   through func_027428; func_027408 tests those bits. func_141010 changes the
 *   mode byte at 0x45. The meaning of the item tests in func_024D98 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x141118; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x141118 */
typedef void (*MovieCompletion)(void *context);

typedef struct TriggerVolume TriggerVolume;

typedef struct Link {
    const TriggerVolume *volume;
    const void *frame;
} Link;

typedef struct State {
    char pad_00[8];
    int stage;
    int movie;
    char pad_10;
    unsigned char active;
    char pad_12[2];
    unsigned char finished;
    unsigned char moving;
} State;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0x54 - 0x46];
    Link *link;
    State *state;
} Obj;

extern int D_002336F0;

extern int func_141638(const void *enabled, const void *input);
extern char *func_01A0E0(void);
extern int func_084588(const TriggerVolume *volume, const float *point);
extern int func_027408(int index, unsigned int bit);
extern void func_026688(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6);
extern int func_024D98(int category, int selector);
extern void func_026530(void);
extern void func_026750(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3);
extern void func_027428(int a, int b, int c);
extern int func_141550(Obj *o, unsigned char id, float x, int n);
extern int func_087DE0(int a);
extern void func_141010(Obj *o, unsigned char from, int to);
extern void func_1415D0(void *context);

static __inline__ int StageRow(int stage)
{
    if (stage == 0x16)
        stage = 3;
    else if (stage == 0x17)
        stage = 6;
    return stage;
}

static __inline__ int Pressed(int pad, int mask)
{
    return (func_087DE0(pad) & mask) != 0;
}

void func_141118(Obj *o)
{
    Link *link = o->link;
    State *st = o->state;
    int pressed;
    int started;
    int stage;
    int movie;

    if (link == 0)
        return;
    if (st == 0)
        return;
    if (st->moving) {
        if (!func_141638(o, link->frame))
            return;
        st->moving = 0;
    }
    if (!func_084588(link->volume, (const float *)func_01A0E0()))
        return;
    pressed = 0;
    started = 0;
    if (D_002336F0 == 3) {
        if (!func_027408(8, 3) && !st->active) {
            st->finished = 0;
            st->movie = 3;
            st->stage = 3;
            st->active = 1;
            started = 1;
            func_026688(3, 1, func_1415D0, 0, o, -1, 1);
        }
        if (!func_027408(StageRow(D_002336F0) * 2 + 2, 4) && func_024D98(0x14, -1) && !st->active) {
            stage = D_002336F0;
            st->finished = 0;
            st->active = 1;
            st->movie = 4;
            st->stage = stage;
            started = 1;
            func_026688(4, 1, func_1415D0, 0, o, -1, 1);
        }
        if (st->active) {
            if (!st->finished)
                started = 1;
            else
                st->active = 0;
        }
    } else if (D_002336F0 == 0x17) {
        if (!func_027408(0xE, 3) && !st->active) {
            st->finished = 0;
            st->active = 1;
            started = 1;
            func_026530();
            st->stage = 6;
            st->movie = 3;
            func_026750(6, 3, 1, func_1415D0, 0, o, -1, 1);
        }
        movie = 4;
        if (!func_027408(0xE, movie) && func_024D98(0x12, -1) && !st->active) {
            st->movie = movie;
            st->finished = 0;
            st->active = 1;
            st->stage = 6;
            func_026750(6, movie, 0, func_1415D0, 0, o, -1, 1);
            started = 1;
            func_027428(0xE, 1, movie);
            func_027428(0xAC, 1, movie);
        }
        if (st->active) {
            if (!st->finished)
                started = 1;
            else
                st->active = 0;
        }
    }
    if (!started) {
        func_141550(o, 1, 2.0f, 2);
        pressed = Pressed(2, 0x1000);
    }
    if (pressed)
        func_141010(o, o->mode, 2);
}
