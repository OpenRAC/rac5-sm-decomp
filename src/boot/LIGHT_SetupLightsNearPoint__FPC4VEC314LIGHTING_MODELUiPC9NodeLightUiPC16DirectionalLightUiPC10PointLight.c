/* RAC5 role
 * Symbol: LIGHT_SetupLightsNearPoint__FPC4VEC314LIGHTING_MODELUiPC9NodeLightUiPC16DirectionalLightUiPC10PointLight
 * Name: LIGHT_SetupLightsNearPoint
 * Kind: recovered
 * Subsystem: Graphics / Lighting
 * Confidence: high
 * Behavior: Appends the lights that affect a point to the current display list,
 *   with a limit of 0x400, and moves both write pointers of the list past the
 *   new data.
 * Evidence: The boot symbol table names this address. The larger overload with
 *   a destination and a size writes the data and returns its end.
 * Scope: SCUS_976.15, BOOT 0x01E88968, one placement
 */

/* USA boot 0x01E88968, 112 bytes. The accepted wrapper with node lights only
 * declares this body void. The write position is read before the call.
 */
typedef struct DisplayList {
    int pad0;
    unsigned int *limit;   /* 0x04 */
    unsigned int *cursor;  /* 0x08 */
} DisplayList;

extern DisplayList *g_displist; /* 0x01F78BC4 */

extern unsigned int *
LIGHT_SetupLightsNearPoint__FPUiUiPC4VEC314LIGHTING_MODELUiPC9NodeLightUiPC16DirectionalLightUiPC10PointLight(
    unsigned int *dst, unsigned int size, const void *position, int model,
    unsigned int count, const void *node_light, unsigned int n_directional,
    const void *directional, unsigned int n_point, const void *point);

void
LIGHT_SetupLightsNearPoint__FPC4VEC314LIGHTING_MODELUiPC9NodeLightUiPC16DirectionalLightUiPC10PointLight(
    const void *position, int model, unsigned int count, const void *node_light,
    unsigned int n_directional, const void *directional, unsigned int n_point,
    const void *point) {
    DisplayList *dl = g_displist;
    unsigned int *start = dl->cursor;
    unsigned int *end =
        LIGHT_SetupLightsNearPoint__FPUiUiPC4VEC314LIGHTING_MODELUiPC9NodeLightUiPC16DirectionalLightUiPC10PointLight(
            start, 0x400, position, model, count, node_light,
            n_directional, directional, n_point, point);
    dl->limit = end + 4;
    dl->cursor = end;
}
