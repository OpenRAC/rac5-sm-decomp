/* USA boot SCUS_976.15 at 0x01E6C368 (56 bytes).
 * Initializes the MCP transition unit's four-float object during default-priority
 * startup.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F61E20;

void func_01E6C368(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F61E20.x = 0.0f;
        D_01F61E20.w = 1.0f;
        D_01F61E20.z = 0.0f;
        D_01F61E20.y = 0.0f;
    }
}
