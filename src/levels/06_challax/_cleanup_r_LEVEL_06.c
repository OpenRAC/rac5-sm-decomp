extern char D_0021C8E0[];
struct TriggerVolume;
extern int func_07D818(const struct TriggerVolume *volume, const float *point);

void _cleanup_r(void *value)
{
    func_07D818((const struct TriggerVolume *)value, (const float *)D_0021C8E0);
}
