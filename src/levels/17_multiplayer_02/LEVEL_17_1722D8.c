/* RAC5 role
 * Symbol: func_1722D8
 * Name: ExpireAfterDelay
 * Kind: descriptive
 * Subsystem: Multiplayer / Objects
 * Confidence: high
 * Behavior: Shuts an object down with func_06FF78 when the value at 0x70 is
 *   above 2.5.
 * Evidence: The value is an age that another function advances. func_06FF78
 *   calls the release callback of the class and marks the object as ended.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1722D8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1722D8 */
typedef struct {
    char pad[0x70];
    float f70;
} S;

void func_06FF78(S *s, int v);

void func_1722D8(S *s)
{
    if (s->f70 > 2.5f) {
        func_06FF78(s, 1);
    }
}
