/* RAC5 role
 * Symbol: func_10FB78
 * Name: UpdateAndDrawFadeMarker
 * Kind: descriptive
 * Subsystem: Frontend / HUD marker
 * Confidence: medium
 * Behavior: Returns 0 when no rectangle is given. Otherwise it raises the
 *   fade of the marker with the given id by 1/12 while its state is 6, lowers
 *   it by 1/12 in any other state, and clamps it between 0 and 1. When the
 *   state is 5 and the id is below 7 it forwards the rectangle to func_09A960,
 *   and while the fade is not zero it draws sprite 0x30 at the rectangle
 *   center with the fade as alpha. It returns 1 only when the state is 5 and
 *   the id is below 7.
 * Evidence: func_10FB48 returns the state stored for the id, func_10F9E0
 *   returns the per-id value passed to func_09A960, and func_09A9E0 receives
 *   the center, four equal colors and a scale derived from D_001A2F64. The
 *   meaning of states 5 and 6 and of the counter D_001A2F64 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x10FB78; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x10FB78 */
typedef struct {
    float fade;
    char pad04[0x820];
} Marker;

typedef struct {
    int x0;
    int y0;
    int x1;
    int y1;
} MarkerRect;

struct Shorts;

extern Marker D_002DD054[];
extern unsigned int D_001A2F64;

extern int func_10FB48(unsigned int id);
extern int func_10F9E0(unsigned int id);
extern void func_09A960(void *first, struct Shorts *object, int extra);
extern void func_09A9E0(int idx, short a, short b, int c, int d, int e, int f,
                        float x, float y, float z);

int func_10FB78(unsigned int id, MarkerRect *rect, int arg)
{
    Marker *m;
    int ok;
    int x;
    int y;
    int col;
    float ticks;

    if (rect == 0) {
        return 0;
    }
    m = &D_002DD054[id];
    ok = 1;
    if (func_10FB48(id) == 6) {
        m->fade = m->fade + 0.083333336f;
        if (1.0f < m->fade) {
            m->fade = 1.0f;
        }
    } else {
        m->fade = m->fade - 0.083333336f;
        if (m->fade < 0.0f) {
            m->fade = 0.0f;
        }
    }
    if (func_10FB48(id) != 5) {
        ok = 0;
    }
    if (!(id < 7)) {
        ok = 0;
    }
    if (ok != 0) {
        func_09A960((void *)func_10F9E0(id), (struct Shorts *)rect, arg);
    }
    if (m->fade != 0.0f) {
        x = (rect->x0 + rect->x1) / 2;
        y = (rect->y1 + rect->y0) / 2;
        ticks = (float)D_001A2F64;
        col = ((int)(m->fade * 255.0f) << 24) | 0xFFFFFF;
        func_09A9E0(0x30, x, y, col, col, col, col,
                    1.0f, 1.0f, ticks * 8.0f / 30.0f);
    }
    return ok;
}
