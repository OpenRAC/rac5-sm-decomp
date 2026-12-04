/* USA boot SCUS_976.15 at 0x01E64CE0 (56 bytes).
 * Initializes the command line unit's four-float object during default-priority
 * startup.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F4A700;

void func_01E64CE0(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F4A700.x = 0.0f;
        D_01F4A700.w = 1.0f;
        D_01F4A700.z = 0.0f;
        D_01F4A700.y = 0.0f;
    }
}
