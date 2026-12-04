extern char D_0022FB60[];
struct TriggerVolume;
extern int func_084708(const struct TriggerVolume *volume, const float *point);

int _cleanup_r(int a0) {
    return func_084708((const struct TriggerVolume *)a0, (const float *)D_0022FB60);
}
