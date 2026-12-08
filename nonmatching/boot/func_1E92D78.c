/*
 * USA boot candidate at 0x01E92D78; anonymous body extent 108 bytes.
 * Local GNU EE replay reproduces the complete body and the
 * boundary check verifies the following zero alignment word.
 * Pinned qualification is pending.
 *
 * This callback-shaped reconstruction updates observed positional-record
 * fields. `long` is a measured ABI carrier; source spelling and the indirect
 * dispatcher contract are not established. The callback data conversion
 * and result behavior remain provisional.
 */
typedef struct SND_Positional {
    int state;
    char _pad04[0x04];
    int result;
    char _pad0C[0x10];
    unsigned char field1C;
    unsigned char field1D;
    unsigned char field1E;
    unsigned char field1F;
    char _pad20[0x38];
} SND_Positional;

extern void func_1E92AB0(SND_Positional *sound);

void func_1E92D78(int result, long data)
{
    SND_Positional *sound = (SND_Positional *)(unsigned int)data;
    int previous;

    if (sound != 0) {
        previous = sound->state;
        sound->state = 3;
        sound->result = result;
        if (result == 0) {
            func_1E92AB0(sound);
        } else if (previous == 6) {
            sound->field1E = 1;
        } else if (sound->field1C != 0) {
            sound->field1D = 1;
        }
    }
}
