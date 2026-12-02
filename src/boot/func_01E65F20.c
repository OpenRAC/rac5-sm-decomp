/* USA boot SCUS_976.15 at 0x01E65F20 (56 bytes).
 * Initializes the MCP unit's four-float object during default-priority
 * startup.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F5FAC0;

void func_01E65F20(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F5FAC0.x = 0.0f;
        D_01F5FAC0.w = 1.0f;
        D_01F5FAC0.z = 0.0f;
        D_01F5FAC0.y = 0.0f;
    }
}
