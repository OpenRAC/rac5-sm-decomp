/* LEVEL_16:0x112CE8. Select the first player for index zero and the
 * second player for any nonzero index, if the second slot is active.
 *
 * The pinned GNU EE route links all 36 body bytes at LEVEL_16:0x112CE8.
 * The four other USA multiplayer placements differ in 2–4 words, first at
 * +0x04, +0x08 or +0x10, under the same absolute symbol bindings. Reopen
 * when the level resolver supports reviewed per-module data bindings and
 * the callers agree on the index and pointer return contract.
 */
typedef struct MultiplayerPlayer {
    unsigned char fields_before_active[0xf4];
    unsigned int active;
} MultiplayerPlayer;

extern MultiplayerPlayer D_001E4090;
extern MultiplayerPlayer D_001E7A80;

MultiplayerPlayer *func_112CE8(int index)
{
    if (index == 0)
        return &D_001E4090;

    return D_001E7A80.active ? &D_001E7A80 : 0;
}
