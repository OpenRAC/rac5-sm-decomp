/* USA boot SCUS_976.15 at 0x01E73E28 (56 bytes).
 * Initializes the skyboard transition exhaust unit's four-float object during default-priority
 * startup.
 * Extracted from static_init_01E73E28 in the retained SkyboardTransExhaust
 * registration source. The linked code keeps the observed write order.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F67DD8;

void func_01E73E28(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F67DD8.x = 0.0f;
        D_01F67DD8.w = 1.0f;
        D_01F67DD8.z = 0.0f;
        D_01F67DD8.y = 0.0f;
    }
}
