/* RAC5 role
 * Symbol: func_132678
 * Name: BeginCameraFrame
 * Kind: descriptive
 * Subsystem: Giant Clank / Camera
 * Confidence: medium
 * Behavior: Copies the current camera position of the rig record to its
 *   last-frame copy, once in double and once in float precision. It then sets
 *   the clip range to 5 and 3000 units, sets black fog from 500 units to the
 *   global far distance with density 1000, and stores all ones in the global
 *   flag word.
 * Evidence: LEVEL_15 0x1324A0 initialises the same record D_002F3D20 with
 *   two copies of one double position and two copies of its float form.
 *   FOG_SetProperties is an imported symbol. That func_000CF8 receives a near
 *   and a far distance is inferred from the values, and the meaning of the
 *   word written by func_014B38 is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x132678, LEVEL_21.REL + 0x132678; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x132678 */
typedef struct {
    double x;
    double y;
    double z;
} DVec3;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    DVec3 position;
    DVec3 last_position;
    Vec3 view;
    Vec3 last_view;
} Rig;

extern Rig D_002F3D20;
extern float D_0015DFA0;

extern void *memcpy(void *d, const void *s, unsigned int n);
extern void func_000CF8(float a0, float a1);
extern void FOG_SetProperties__FUiffUif(unsigned int camera, float near, float far, unsigned int color, float density);
extern void func_014B38(unsigned int value);

void func_132678(void)
{
    memcpy(&D_002F3D20.last_position, &D_002F3D20.position, sizeof(DVec3));
    memcpy(&D_002F3D20.last_view, &D_002F3D20.view, sizeof(Vec3));
    func_000CF8(5.0f, 3000.0f);
    FOG_SetProperties__FUiffUif(0, 500.0f, D_0015DFA0, 0xFF000000, 1000.0f);
    func_014B38(0xFFFFFFFF);
}
