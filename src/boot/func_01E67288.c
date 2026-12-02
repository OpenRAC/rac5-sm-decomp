/* USA boot SCUS_976.15 at 0x01E67288 (56 bytes).
 * Initializes the MCP update unit's four-float object during default-priority
 * startup.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F5FB00;

void func_01E67288(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F5FB00.x = 0.0f;
        D_01F5FB00.w = 1.0f;
        D_01F5FB00.z = 0.0f;
        D_01F5FB00.y = 0.0f;
    }
}
