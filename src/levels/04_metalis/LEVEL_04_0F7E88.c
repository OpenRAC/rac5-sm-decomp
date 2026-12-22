/* RAC5 role
 * Symbol: func_0F7E88
 * Name: ExtendBeamEffect
 * Kind: descriptive
 * Subsystem: Effects / Beams
 * Confidence: medium
 * Behavior: Continues a beam effect between two points with the settings of
 *   one table entry and returns the running effect. The arguments after the
 *   index are the start point, the end point, the axes and the effect returned
 *   by the previous call, or null.
 * Evidence: func_0F7A00 takes a state record on the first call and advances
 *   the beam between the two points; the settings are 52-byte entries of the
 *   table D_0034BD3C. The entries are not named.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0F7E88; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0F7E88 */
typedef struct { unsigned char bytes[52]; } Entry;
typedef struct Effect Effect;

extern Entry D_0034BD3C[];
extern Effect *func_0F7A00(Entry *entry, const float *from, const float *to, const float *axes, Effect *effect);

Effect *func_0F7E88(unsigned int index, const float *from, const float *to, const float *axes, Effect *effect)
{
    return func_0F7A00(&D_0034BD3C[index], from, to, axes, effect);
}
