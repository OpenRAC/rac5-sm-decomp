/* USA boot SCUS_976.15 at 0x01E86EA8 (56 bytes).
 * Initializes the GDE mesh unit's four-float object during default-priority
 * startup.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F78DD0;

void func_01E86EA8(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F78DD0.x = 0.0f;
        D_01F78DD0.w = 1.0f;
        D_01F78DD0.z = 0.0f;
        D_01F78DD0.y = 0.0f;
    }
}
