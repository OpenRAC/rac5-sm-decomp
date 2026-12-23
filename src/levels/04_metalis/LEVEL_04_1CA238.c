/* RAC5 role
 * Symbol: func_1CA238
 * Name: IsTeleporterClockWindow
 * Kind: descriptive
 * Subsystem: Objects / Teleporter
 * Confidence: high
 * Behavior: Tells whether the game clock is between 2:42 and 2:48. The clock
 *   starts at a stored hour, minute and second and runs with the frame
 *   counter. The object argument is not read.
 * Evidence: The frame difference is multiplied by 1/30 and split into
 *   minutes and hours. LEVEL_01:0x1B7468, the update of the teleporter, calls
 *   it with the object: inside the window a hidden teleporter becomes usable.
 *   Why this time of day was chosen is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CA238; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CA238 */
extern unsigned int D_0020D138;
extern unsigned int D_002226B4;
extern float D_002226B0;
extern int D_002226AC;
extern int D_002226A8;

long long func_1CA238(void *object)
{
    unsigned int d;
    float t;
    float el;
    int m0;
    int h0;
    int dm;
    int dh;
    int minute;
    int hour;
    int carry;
    long long result;

    d = D_0020D138 - D_002226B4;
    el = (float)d * 0.033333335f;
    t = D_002226B0 + el;
    m0 = D_002226AC;
    h0 = D_002226A8;
    dm = (int)(t * 0.016666668f);
    dh = (int)(t * 0.00027777778f);
    minute = (m0 + dm) % 60;
    carry = minute < m0;
    hour = (h0 + carry + dh) % 24;
    result = 0;
    if (hour == 2 && minute >= 42) {
        int in = minute < 48;
        result = in;
    }
    return result;
}
