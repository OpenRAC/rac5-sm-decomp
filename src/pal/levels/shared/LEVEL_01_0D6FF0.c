/* RAC5 role
 * Symbol: func_0D6FF0
 * Name: PrepareLocalizedWindow
 * Kind: descriptive
 * Subsystem: Window layout
 * Confidence: medium
 * Behavior: Configures buttons for one language and text combination before laying out the window.
 * Evidence: Language four and a pointer comparison with text 0x1ACE guard func_PAL_L01_0D7590.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0D7ED0
 */

/* Shared level window state and rendering bindings. */
#define WINDOW_PREPARE func_0B2BE8
#define WINDOW_CONTEXT D_001FCA30
#define WINDOW_FRAME D_0032D0F8
#define WINDOW_CACHED_TEXT D_0032D0D8
#define WINDOW_MODE D_00206658
#define WINDOW_STYLE D_0020665C
#define WINDOW_SAVED_STYLE D_00206660
#define WINDOW_ENABLED D_00206664
#define WINDOW_FIRST_LINE D_00206668
#define WINDOW_SECOND_LINE D_0020666C
#define WINDOW_PENDING_INDEX D_00206678
#define WINDOW_INDEX D_00206680
#define WINDOW_SIZES D_00206688
#define WINDOW_HORIZONTAL_OFFSET D_0020664C
#define WINDOW_VERTICAL_OFFSET D_00206650
#define WINDOW_RESET func_0D6D90
#define WINDOW_NOTIFY func_0B6020
#define WINDOW_DRAW func_0AB500
#define WINDOW_READ_BOUNDS func_0AE708
#define WINDOW_MEASURE_TEXT func_0A9878
#define WINDOW_WIDTH func_0A86E0
#define WINDOW_CENTER_X func_0A8680
#define WINDOW_CENTER_Y func_0A86B0
#define WINDOW_HEIGHT func_0A8798
#define WINDOW_SET_FRAME func_0AB3E0
#define WINDOW_SET_REQUEST func_0D6F88

/* Shared window layout. Each module provides its own state and rendering calls. */

enum { LEFT, TOP, RIGHT, BOTTOM };

typedef struct {
    int edges[4];
} Bounds;

typedef struct {
    int left, top, right, bottom;
    short field10, field12;
    const char *text;
    int field18, field1c;
    unsigned int flags;
    char field24, field25;
    short limit;
} Window;

typedef struct {
    int field00;
    int resource;
    int fields08[4];
} WindowSize;

#ifdef WINDOW_CONTEXT_GETTER
extern void *WINDOW_CONTEXT(void);
#else
extern int WINDOW_CONTEXT[];
#endif
extern Window WINDOW_FRAME;
extern char WINDOW_CACHED_TEXT[32];
extern unsigned int WINDOW_MODE, WINDOW_STYLE, WINDOW_SAVED_STYLE;
extern int WINDOW_ENABLED;
extern const char *WINDOW_FIRST_LINE, *WINDOW_SECOND_LINE;
extern unsigned int WINDOW_PENDING_INDEX, WINDOW_INDEX;
extern WindowSize WINDOW_SIZES[];
extern int WINDOW_HORIZONTAL_OFFSET, WINDOW_VERTICAL_OFFSET;

extern void WINDOW_PREPARE(int *, int, int);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern void WINDOW_RESET(int, int);
extern int WINDOW_NOTIFY(int);
extern void WINDOW_DRAW(Window *);
extern int WINDOW_READ_BOUNDS(int, Bounds *, float);
extern int WINDOW_MEASURE_TEXT(void *);
extern int WINDOW_WIDTH(int *);
extern int WINDOW_CENTER_X(Bounds *);
extern int WINDOW_CENTER_Y(void *);
extern int WINDOW_HEIGHT(int *);
extern void WINDOW_SET_FRAME(Window *, short, short, short, short, int);
extern void WINDOW_SET_REQUEST(unsigned int);

static __inline__ void window_layout(unsigned int mode, int x, int y, const char *text,
                   const char *line1, const char *line2)
{
    Bounds bounds;
    int changed = 0;

#ifdef WINDOW_CONTEXT_GETTER
    WINDOW_PREPARE(WINDOW_CONTEXT(), 3, 1);
#else
    WINDOW_PREPARE(WINDOW_CONTEXT, 3, 1);
#endif
    if (WINDOW_FRAME.text != text || strncmp(text, WINDOW_CACHED_TEXT, 32) != 0) {
        changed = 1;
        WINDOW_RESET(x, y);
        strncpy(WINDOW_CACHED_TEXT, text, 32);
    }

    if (WINDOW_ENABLED != 0) {
        if (WINDOW_MODE == mode && !changed) {
            goto done;
        }
    } else {
        WINDOW_NOTIFY(6);
    }

    {
        unsigned int saved_style = WINDOW_STYLE;
        unsigned int saved_index = WINDOW_PENDING_INDEX;
        WINDOW_ENABLED = 1;
        WINDOW_SAVED_STYLE = saved_style;
        WINDOW_MODE = mode;
        WINDOW_FIRST_LINE = line1;
        WINDOW_SECOND_LINE = line2;
        WINDOW_FRAME.text = text;
        WINDOW_INDEX = saved_index;
        WINDOW_PENDING_INDEX = 0;
    }

    {
        int first = 1;
        int finished = 0;

        do {
            unsigned int fits;

            if (!first) {
                WINDOW_FRAME.flags |= 0x20;
                WINDOW_DRAW(&WINDOW_FRAME);
                WINDOW_FRAME.flags &= ~0x20U;
            }

            fits = 0;
            if (WINDOW_INDEX < 5) {
                unsigned int required = 0;
                int first_width;
                int second_width;

                WINDOW_READ_BOUNDS(WINDOW_SIZES[WINDOW_INDEX].resource, &bounds, 0.0f);
                switch (WINDOW_MODE) {
                case 0:
                    break;
                case 1:
                case 2:
                    required = WINDOW_MEASURE_TEXT((void *)WINDOW_FIRST_LINE) + 16;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                    first_width = WINDOW_MEASURE_TEXT((void *)WINDOW_FIRST_LINE);
                    second_width = WINDOW_MEASURE_TEXT((void *)WINDOW_SECOND_LINE);
                    required = first_width + second_width + 16;
                    break;
                }
                fits = required >= (unsigned int)WINDOW_WIDTH(bounds.edges);
            }

            if (!first) {
                if (!fits && WINDOW_FRAME.bottom > WINDOW_FRAME.limit) {
                    goto finish_layout;
                }
                if (WINDOW_INDEX >= 5) {
                    goto finish_layout;
                }
                ++WINDOW_INDEX;
            }

            {
                short center_x, center_y, width, height;

                WINDOW_READ_BOUNDS(WINDOW_SIZES[WINDOW_INDEX].resource, &bounds, 0.0f);
                first = 0;
                WINDOW_HORIZONTAL_OFFSET = x - WINDOW_CENTER_X(&bounds);
                WINDOW_VERTICAL_OFFSET = y - WINDOW_CENTER_Y(&bounds);
                bounds.edges[LEFT] += WINDOW_HORIZONTAL_OFFSET;
                bounds.edges[RIGHT] += WINDOW_HORIZONTAL_OFFSET;
                bounds.edges[TOP] += WINDOW_VERTICAL_OFFSET;
                bounds.edges[BOTTOM] += WINDOW_VERTICAL_OFFSET;

                center_x = WINDOW_CENTER_X(&bounds);
                center_y = WINDOW_CENTER_Y(&bounds);
                width = WINDOW_WIDTH(bounds.edges);
                height = WINDOW_HEIGHT(bounds.edges);
                WINDOW_SET_FRAME(&WINDOW_FRAME, center_x, center_y, width, height, 0x40602020);
                WINDOW_FRAME.text = text;
                goto next_layout;
            }
finish_layout:
            finished = 1;
next_layout:
            ;
        } while (!finished && WINDOW_INDEX < 5);
    }

    if (mode == 2) {
        WINDOW_SECOND_LINE = line1;
    }
    WINDOW_NOTIFY(6);

done:
    WINDOW_FRAME.text = text;
    WINDOW_SET_REQUEST(1);
}


extern char *D_001F3FAC;
extern const char *func_1324B0(int);
extern void func_PAL_L01_0D7590(int);

void func_0D6FF0(unsigned int mode, int x, int y, const char *text,
                 const char *line1, const char *line2)
{
    if (*(int *)(D_001F3FAC + 0x3C) == 4 && text == func_1324B0(0x1ACE))
        func_PAL_L01_0D7590(5);
    window_layout(mode, x, y, text, line1, line2);
}
