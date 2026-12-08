/*
 * USA boot candidate at 0x01E92E60; anonymous body extent 52 bytes.
 * Local GNU EE replay reproduces the complete body and the
 * boundary check verifies the following zero alignment word.
 * Pinned qualification is pending.
 *
 * This callback-shaped reconstruction updates observed ATRAC-instance fields.
 * `long` is a measured ABI carrier; source spelling and the indirect
 * dispatcher contract are not established. The callback data conversion
 * and result behavior remain provisional.
 */
typedef struct {
    char _pad00[0x70];
    int playing;
    int field74;
    unsigned char field78;
    unsigned char field79;
    unsigned char field7A;
    unsigned char field7B;
} ATRACInstance;

void func_1E92E60(int result, long data)
{
    ATRACInstance *instance = (ATRACInstance *)(unsigned int)data;

    if (instance != 0) {
        if (result == 0) {
            instance->playing = 0;
            instance->field7A = 0;
            instance->field79 = 0;
            instance->field78 = 0;
        }
        instance->field74 = 0;
    }
}
