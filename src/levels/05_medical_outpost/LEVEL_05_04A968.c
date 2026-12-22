/* RAC5 role
 * Symbol: func_04A968
 * Name: UpdateExposureMeter
 * Kind: descriptive
 * Subsystem: Player / Hazard exposure
 * Confidence: high
 * Behavior: Runs the exposure meter of the player each frame. The meter
 *   rises while the exposure flag is set, up to 100, and falls to zero
 *   otherwise. At 100, or when a global request is set, the player is put in
 *   state 0x30 and the warning sound stops. The body is tinted from white to
 *   green by the meter. While exposed, the meter chooses one of four sounds:
 *   the first three loop and restart when the level changes, and the last
 *   plays once.
 * Evidence: D_0021D62C is the frame time step, func_076F18 the tint
 *   function, func_07E070 the positional sound start and func_07E1D8 releases
 *   the voice kept at 0xB34. func_03A100 stores the state code of the player.
 *   The hazard that sets the flag at 0x5D8 is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x04A968; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x04A968 */
typedef struct Sound {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float attenuation_1C;
    float range_20;
} Sound;

typedef struct Player {
    char pad_000[0x59C];
    void *body_59C;
    char pad_5A0[0x5D8 - 0x5A0];
    int exposed_5D8;
    char pad_5DC[0xB28 - 0x5DC];
    float meter_B28;
    float limit_B2C;
    char pad_B30[4];
    void *voice_B34;
    signed char level_B38;
} Player;

extern float D_0021D62C;
extern unsigned char D_001E3B00;
extern Sound *D_001E39A0[4];

extern void func_03A100(Player *player, int code);
extern void func_07E1D8(void *voice);
extern unsigned int func_1DA670(float value);
extern void func_076F18(void *object, unsigned int color, int a2, int a3);
extern void func_07E070(void *object, Sound *sound, void **voice, int loop, int a4, int a5, int priority, int a7, float volume, float pitch, float attenuation, float range);

static inline const float *Min(const float *a, const float *b)
{
    if (*a < *b)
        return a;
    return b;
}

static inline const float *Max(const float *a, const float *b)
{
    if (*b < *a)
        return a;
    return b;
}

static inline unsigned int BlendColor(float t)
{
    unsigned int color;

    color = func_1DA670(t * 0.0f + 255.0f) << 24;
    color |= func_1DA670(t * -170.0f + 255.0f) << 16;
    color |= func_1DA670(t * 0.0f + 255.0f) << 8;
    color |= func_1DA670(t * -170.0f + 255.0f);
    return color;
}

static inline void StopVoice(Player *player)
{
    if (player->voice_B34 != 0) {
        func_07E1D8(player->voice_B34);
        player->voice_B34 = 0;
    }
}

static inline void PlaySound(Player *player, Sound *sound, void **voice)
{
    func_07E070(player->body_59C, sound, voice, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->attenuation_1C, sound->range_20);
}

static inline void UpdateLevel(Player *player)
{
    if (player->meter_B28 == 0.0f)
        player->level_B38 = -1;
    else if (player->meter_B28 < 33.33f)
        player->level_B38 = 0;
    else if (player->meter_B28 >= 33.33f && player->meter_B28 < 66.66f)
        player->level_B38 = 1;
    else if (player->meter_B28 >= 66.66f && player->meter_B28 < 100.0f)
        player->level_B38 = 2;
    else
        player->level_B38 = 3;
}

static inline Sound *GetSound(const Player *player)
{
    return player->level_B38 != -1 ? D_001E39A0[player->level_B38] : 0;
}

void func_04A968(Player *player)
{
    float limit;
    float zero;
    unsigned char old;
    signed char level;
    Sound *sound;

    if (player->exposed_5D8 != 0) {
        limit = 100.0f;
        player->meter_B28 += D_0021D62C * 1.5f;
        player->meter_B28 = *Min(&player->meter_B28, &limit);
    } else if (player->meter_B28 != 0.0f) {
        zero = 0.0f;
        player->meter_B28 -= D_0021D62C * 0.65f;
        player->meter_B28 = *Max(&player->meter_B28, &zero);
    }
    if (player->meter_B28 == 100.0f || D_001E3B00 != 0) {
        func_03A100(player, 0x30);
        StopVoice(player);
        D_001E3B00 = 0;
    }
    if (player->meter_B28 != 0.0f)
        func_076F18(player->body_59C, BlendColor(player->meter_B28 / player->limit_B2C), 1, 0);
    if (player->exposed_5D8 != 0) {
        old = player->level_B38;
        UpdateLevel(player);
        sound = GetSound(player);
        level = player->level_B38;
        if (level != -1) {
            if (level == 3) {
                StopVoice(player);
                if (D_001E39A0[3] != 0)
                    PlaySound(player, D_001E39A0[3], 0);
            } else if (player->voice_B34 == 0 && sound != 0) {
                PlaySound(player, sound, &player->voice_B34);
            } else if (old != player->level_B38 && sound != 0) {
                func_07E1D8(player->voice_B34);
                player->voice_B34 = 0;
                PlaySound(player, sound, &player->voice_B34);
            }
            return;
        }
    }
    StopVoice(player);
}
