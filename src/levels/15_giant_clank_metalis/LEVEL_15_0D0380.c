/* RAC5 role
 * Symbol: func_0D0380
 * Name: RandomizeTracks
 * Kind: descriptive
 * Subsystem: Moby / Random motion tracks
 * Confidence: medium
 * Behavior: Fills one start record and then count further records of 16
 *   bytes with random values. The start record gets a position pair and a
 *   rotation pair from func_0E7220 with four limits read at 0x08 of the
 *   settings. Every following record gets two pairs, each from func_0E70C0
 *   with a low and a high bound of the settings, which are 0x40 bytes apart
 *   from record to record.
 * Evidence: func_0E70C0 is the routine that writes two values from a low and
 *   a high bound, and func_0E7220 takes angle and radius limits. The callers
 *   LEVEL_01_17E628 and LEVEL_01_142B88 pass a count of 2 with constant
 *   tables. The loop runs at least once. The meaning of the tracks is
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D0380, LEVEL_21.REL + 0x0D0380; 14
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D0380 */
typedef struct Range {
    int pad_00;
    float low;
    float high;
} Range;

typedef struct Band {
    Range ranges[2];
    char pad_18[0x28];
} Band;

typedef struct Pair {
    float x;
    float y;
} Pair;

typedef struct Track {
    Pair pairs[2];
} Track;

typedef struct Limits {
    float angle_min;
    float angle_max;
    float radius_min;
    float radius_max;
} Limits;

typedef struct Settings {
    char pad_00[8];
    Limits limits;
    Band bands[1];
} Settings;

extern void func_0E7220(float *position, float *rotation, float angle_min, float angle_max, float radius_min, float radius_max);
extern void func_0E70C0(float low, float high, float *out);

static inline void Fill(Track *track, const Band *band)
{
    unsigned int j;

    for (j = 0; j < 2; j++) {
        func_0E70C0(band->ranges[j].low, band->ranges[j].high, &track->pairs[j].x);
    }
}
void func_0D0380(Track *track, const Settings *settings, int count)
{
    const Limits *limits = &settings->limits;
    Track *out;
    Track *end;
    const Band *band;

    func_0E7220(&track->pairs[0].x, &track->pairs[1].x, limits->angle_min, limits->angle_max, limits->radius_min, limits->radius_max);
    out = track + 1;
    end = out + count;
    band = settings->bands;
    do {
        Fill(out, band);
        out++;
        band++;
    } while (out != end);
}
