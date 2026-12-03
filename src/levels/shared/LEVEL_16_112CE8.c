/* Select the first player for index zero, or the active second player. */
typedef struct MultiplayerPlayer {
    unsigned char fields_before_active[0xf4];
    unsigned int active;
} MultiplayerPlayer;

extern MultiplayerPlayer D_001E4090;
extern MultiplayerPlayer D_001E7A80;

void *func_112CE8(int index)
{
    if (index == 0)
        return &D_001E4090;

    return D_001E7A80.active ? &D_001E7A80 : 0;
}
