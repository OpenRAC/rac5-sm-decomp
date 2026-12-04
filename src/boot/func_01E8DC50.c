/* USA boot SCUS_976.15 at 0x01E8DC50 (56 bytes).
 * Initializes the HIG platform system unit's four-float object during default-priority
 * startup.
 * Isolated pinned GNU -O2 -G0 and SN link reproduce all 56 bytes.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} InitVector;

extern InitVector D_01F7E680;

void func_01E8DC50(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_01F7E680.x = 0.0f;
        D_01F7E680.w = 1.0f;
        D_01F7E680.z = 0.0f;
        D_01F7E680.y = 0.0f;
    }
}
