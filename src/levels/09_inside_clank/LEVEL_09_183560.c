/* RAC5 role
 * Symbol: func_183560
 * Name: RelocateSparkPath
 * Kind: descriptive
 * Subsystem: Level objects / Spark
 * Confidence: medium
 * Behavior: Turns the path offset in the parameters of an electric spark
 *   into an address by adding the base of the level data. An offset of zero is
 *   left alone.
 * Evidence: No direct call exists: the address is stored in the class
 *   descriptor of Lvl09Spark at 0x20C8DC, after its activate, deactivate and
 *   update callbacks. LEVEL_09:0x182E70 (Lvl09Spark::update) uses the first
 *   word of the same parameters as a path, and D_001F0894 is the base that
 *   other accepted relocation code adds. The original name of the slot is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x183560; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x183560 */
typedef struct {
    int path;
} Params;

typedef struct {
    char pad00[0x54];
    Params *params;
} Object;

extern int D_001F0894;

void func_183560(Object *object)
{
    Params *params = object->params;

    if (params->path != 0) {
        params->path = D_001F0894 + params->path;
    }
}
