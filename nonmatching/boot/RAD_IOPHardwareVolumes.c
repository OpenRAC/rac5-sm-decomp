/* USA boot RAD_IOPHardwareVolumes (280 body bytes).
 * Isolated gnu-ee-trial link gives 276 bytes and 56 differing words.
 * The first differing word starts at byte 4.
 * Recover the separate packet and readiness address lifetimes across retries.
 */
struct HardwareVolumesPacket {
    unsigned int header[3];
    int command;
    int enable;
    int left;
    int right;
    int left_effect;
    int right_effect;
};

extern struct HardwareVolumesPacket D_01FD3C00;
extern volatile int D_01FD3D2C;
extern int D_01FD3D20;
extern volatile int D_01EFC168;
extern int sceSifSendCmd(int, int, int, int, int, int);
extern int isceSifSendCmd(int, int, int, int, int, int);

int RAD_IOPHardwareVolumes(int enable, int left, int right,
                           int left_effect, int right_effect)
{
    int attempt;
    struct HardwareVolumesPacket *packet = &D_01FD3C00;

    for (attempt = 0; attempt < 32; ++attempt) {
        int (*send)(int, int, int, int, int, int);

        while (!D_01FD3D2C)
            ;
        packet->enable = enable;
        packet->command = 5;
        packet->left = left;
        packet->right = right;
        packet->left_effect = left_effect;
        packet->right_effect = right_effect;
        send = D_01EFC168 ? isceSifSendCmd : sceSifSendCmd;
        if (send(D_01FD3D20, (int)&D_01FD3C00, sizeof(D_01FD3C00), 0, 0, 0))
            return 1;
    }
    return 0;
}
