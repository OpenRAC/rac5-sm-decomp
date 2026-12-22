/* RAC5 role
 * Symbol: func_1D9AE0
 * Name: UpdateHighlightTimer
 * Kind: inferred
 * Subsystem: Player effects / Highlight
 * Confidence: medium
 * Behavior: Updates the timer in D_003A22F8 while its active byte is set,
 *   and clears the timer and both bytes when it reaches zero. The remaining
 *   time picks one of three highlight modes. The function then registers a
 *   highlight with that mode for six tracked objects, or for one object when a
 *   player byte is set, skipping objects that already have one. An extra
 *   object with a fixed definition id copies the first object's entry. The
 *   timer drops by 1 when a highlight was added.
 * Evidence: func_07A270 tests whether an object is in the effect table,
 *   func_07A1E0 adds an entry with a colour and mode, and func_07A300
 *   duplicates an entry under a new key. The role of the tracked objects in
 *   D_0023E540 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1D9AE0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1D9AE0 */
typedef struct {
    float f0;
    unsigned char b4;
    unsigned char b5;
} Gauge;
typedef struct { char pad0[0x24]; unsigned id; } Kind;
typedef struct { char pad0[0x40]; Kind *kind; } Ent;
typedef struct {
    char pad0[0x59C];
    void *v59C;
    char pad5A0[4];
    Ent *q5A4;
    char pad5A8[0x5B8 - 0x5A8];
    void *arr[6];
} Hud;
typedef struct { char pad0[0x1C7E]; signed char b1C7E; } Pl;
extern Gauge D_003A22F8;
extern Hud D_0023E540;
extern Pl *D_001FCFAC;
extern int func_07A270(void *value);
extern void func_07A1E0(void *a0, unsigned int a1, int a2, int a3);
extern void func_07A300(int a, int b);

void func_1D9AE0(void)
{
    int mode;
    int hit;
    unsigned i;
    Hud *h = &D_0023E540;

    mode = 1;
    if (D_003A22F8.b4) {
        if (D_003A22F8.f0 > 10.000499725341797f) {
            mode = 0;
        } else if (D_003A22F8.f0 > 4.999499797821045f) {
            mode = 1;
        } else if (D_003A22F8.f0 > 0.0f) {
            mode = 2;
        } else {
            D_003A22F8.f0 = 0.0f;
            D_003A22F8.b4 = 0;
            D_003A22F8.b5 = 0;
            return;
        }
    }
    if (D_003A22F8.b4) {
        hit = 0;
        if (D_001FCFAC->b1C7E == 0) {
            for (i = 0; i < 6; i++) {
                if (!func_07A270(h->arr[i])) {
                    hit = 1;
                    func_07A1E0(h->arr[i], 0xFF4040FFu, mode, 0);
                }
            }
        } else {
            if (!func_07A270(h->v59C)) {
                hit = 1;
                func_07A1E0(h->v59C, 0xFF4040FFu, mode, 0);
            }
        }
        if (h->q5A4 != 0 && h->q5A4->kind->id == 0x9707D8E6u) {
            if (D_003A22F8.b5 != 0 && !func_07A270(h->q5A4)) {
                func_07A1E0(h->q5A4, 0xFF4040FFu, mode, 0);
            } else if (D_003A22F8.b5 == 0) {
                func_07A300((int)h->q5A4, (int)h->arr[0]);
                D_003A22F8.b5 = 1;
            }
        } else {
            D_003A22F8.b5 = 0;
        }
        if (hit)
            D_003A22F8.f0 = D_003A22F8.f0 - 1.0f;
    }
}
