/* RAC5 role
 * Symbol: func_0A9180
 * Name: DrawHudValueSlots
 * Kind: descriptive
 * Subsystem: HUD / Drawing
 * Confidence: medium
 * Behavior: Draws each active slot of a four-slot table. For a slot it
 *   submits three layout elements, the last one in the slot's colour, then
 *   prints the slot's integer at one layout position and its label element in
 *   the rectangle of another.
 * Evidence: D_002F8DD8 holds four 20-byte records with an active word, the
 *   value, a label number and a colour. func_0A5478 reads the rectangles 0x3A
 *   and 0x36 plus the slot number, func_09FA00 stores the drawing colour, and
 *   sprintf formats the value with D_001E4948. The per-frame HUD drawing
 *   sequence calls this body. func_0A6170 is not documented yet, and what the
 *   four values count is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0A9180; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0A9180 */
typedef struct {
    char pad00[4];
    int active;
    int points;
    int label;
    int color;
} Slot;

typedef struct {
    char pad00[8];
    short x;
    short padA;
    short y;
    short padE;
} Rect;

extern Slot D_002F8DD8[4];
extern char D_001E4948[];
extern void func_0A6170(int id, int a, int b, int c, unsigned int field, float f0, float f1, float f2, float f3);
extern void func_09FA00(int color);
extern void func_09FA10(unsigned int color);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0A5478(int id, Rect *r, float f);
extern void func_0A1C10(short x, short y, char *s);
extern void func_0A4290(int label, Rect *r, unsigned int color);

static __inline__ void Fx(int id, int a)
{
    func_0A6170(id, a, 0, 0, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
}

void func_0A9180(void)
{
    Rect r;
    char buf[16];
    unsigned int i;
    int color;

    i = 0;
    do {
        if (D_002F8DD8[i].active != 0) {
            color = D_002F8DD8[i].color;
            Fx(i + 0x307, 0);
            Fx(i + 0x30B, 0);
            func_09FA00(color);
            Fx(i + 0x30F, 4);
            func_09FA10(0xFFFFFFFF);
            sprintf(buf, D_001E4948, D_002F8DD8[i].points);
            func_0A5478(i + 0x3A, &r, 0.0f);
            func_0A1C10(r.x, r.y, buf);
            func_0A5478(i + 0x36, &r, 0.0f);
            func_0A4290(D_002F8DD8[i].label, &r, 0xFFFFFFFF);
        }
        i++;
    } while (i < 4);
}
