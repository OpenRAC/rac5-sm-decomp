/* RAC5 role
 * Symbol: func_0C72F0
 * Name: UpdateTimedFade
 * Kind: inferred
 * Subsystem: Menu / Fade
 * Confidence: medium
 * Behavior: Advances a timed fade and switches to the finished state when
 *   its time is over; tells whether it still runs.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C72F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C72F0 */
extern int func_0C71F0(void *m, int buttons);

typedef struct {
    char pad0[4];
    int f4;
    char pad8[4];
    int f0C;
    int f10;
    char pad14[8];
    float f1C;
    float f20;
    float f24;
    char pad28[0x4C - 0x28];
    int f4C;
} Thing;

int func_0C72F0(Thing *m, int buttons)
{
    if (m->f4 == 0) {
        m->f4C = -2;
    }

    switch (m->f4C) {
    case -2:
    case -1:
    case 0:
        break;
    case 1:
        func_0C71F0(m, buttons);
        break;
    case 3:
        m->f24 = m->f24 + m->f1C;
        if (m->f20 < m->f24) {
            m->f4C = 1;
            m->f0C = m->f10;
            m->f24 = 0.0f;
        }
        break;
    case 2:
        m->f24 = m->f24 - m->f1C;
        if (m->f24 < -m->f20) {
            m->f4C = 1;
            m->f0C = m->f10;
            m->f24 = 0.0f;
        }
        break;
    }

    return m->f4C != 0;
}
