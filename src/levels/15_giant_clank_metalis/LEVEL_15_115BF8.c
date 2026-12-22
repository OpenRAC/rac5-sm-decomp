/* RAC5 role
 * Symbol: func_115BF8
 * Name: ExtendTrailEffect
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Continues a trail effect between two points with the settings of
 *   one table entry and returns the handle of the trail. The arguments after
 *   the index are the start point, the end point, the matrix and the handle
 *   returned by the previous call.
 * Evidence: func_115798 receives the 52-byte entry of the table D_002F29C4
 *   with the other four arguments. The particle update stores the returned
 *   handle and passes it back on the next step. The entries are not named.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x115BF8, LEVEL_21.REL + 0x115BF8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x115BF8 */
typedef struct { unsigned char bytes[52]; } Entry;
typedef struct Effect Effect;

extern Entry D_002F29C4[];
extern Effect *func_115798(Entry *entry, const float *from, const float *to, const float *axes, Effect *effect);

Effect *func_115BF8(unsigned int index, const float *from, const float *to, const float *axes, Effect *effect)
{
    return func_115798(&D_002F29C4[index], from, to, axes, effect);
}
