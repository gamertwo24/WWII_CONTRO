
#include "plugin_common.h"
#include "Common.h"
#include <Patcher.h>
#include "pad.h"

attr_public const char* g_pluginName = "WWII_CONTROL";
attr_public const char* g_pluginDesc = "Call of Duty WWII";
attr_public const char* g_pluginAuth = "WWII CONTROL Project";
attr_public u32 g_pluginVersion = 0x00000102;

HOOK_INIT(scePadRead);
HOOK_INIT(scePadReadState);

static Patcher* scePadReadExtPatcher = NULL;
static Patcher* scePadReadStateExtPatcher = NULL;

static bool g_menu_open = false;
static bool g_combo_previous = false;

static void check_menu_combo(ScePadData* data)
{
    bool pressed =
        (data->buttons & SCE_PAD_BUTTON_L1) &&
        (data->buttons & SCE_PAD_BUTTON_R1);

    if (pressed && !g_combo_previous)
    {
        g_menu_open = !g_menu_open;

        if (g_menu_open)
            NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL: Menu opened");
        else
            NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL: Menu closed");
    }

    g_combo_previous = pressed;
}

int32_t scePadRead_hook(int32_t handle, ScePadData* pData, int32_t num)
{
    int ret = scePadReadExt(handle, pData, num);

    if (ret <= 0)
        return ret;

    for (int i = 0; i < ret; i++)
        check_menu_combo(&pData[i]);

    return ret;
}

int32_t scePadReadState_hook(int32_t handle, ScePadData* pData)
{
    int ret = scePadReadStateExt(handle, pData);

    if (ret)
        return ret;

    check_menu_combo(pData);

    return ret;
}

int32_t attr_public plugin_load(int32_t argc, const char* argv[])
{
    (void)argc;
    (void)argv;

    final_printf("[WWII CONTROL] Starting controller hooks.\n");

    char module[256];
    snprintf(module, sizeof(module),
        "/%s/common/lib/libScePad.sprx",
        sceKernelGetFsSandboxRandomWord());

    int h = 0;
    int load_ret = sys_dynlib_load_prx(module, &h);

    if (load_ret < 0)
    {
        final_printf("[WWII CONTROL] Pad module load failed: %d\n", load_ret);
        return -1;
    }

    scePadReadExtPatcher = malloc(sizeof(Patcher));
    scePadReadStateExtPatcher = malloc(sizeof(Patcher));

    if (!scePadReadExtPatcher || !scePadReadStateExtPatcher)
    {
        final_printf("[WWII CONTROL] Patcher allocation failed.\n");
        return -1;
    }

    Patcher_Construct(scePadReadExtPatcher);
    Patcher_Construct(scePadReadStateExtPatcher);

    uint8_t patch_read[5] = {0x31, 0xC9, 0x90, 0x90, 0x90};
    Patcher_Install_Patch(
        scePadReadExtPatcher,
        (uint64_t)scePadReadExt,
        patch_read,
        sizeof(patch_read)
    );

    uint8_t patch_state[5] = {0x31, 0xD2, 0x90, 0x90, 0x90};
    Patcher_Install_Patch(
        scePadReadStateExtPatcher,
        (uint64_t)scePadReadStateExt,
        patch_state,
        sizeof(patch_state)
    );

    g_menu_open = false;
    g_combo_previous = false;

    HOOK32(scePadRead);
    HOOK32(scePadReadState);

    NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL loaded");

    final_printf("[WWII CONTROL] Controller hooks installed.\n");

    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[])
{
    (void)argc;
    (void)argv;

    UNHOOK(scePadRead);
    UNHOOK(scePadReadState);

    if (scePadReadExtPatcher)
    {
        Patcher_Destroy(scePadReadExtPatcher);
        free(scePadReadExtPatcher);
        scePadReadExtPatcher = NULL;
    }

    if (scePadReadStateExtPatcher)
    {
        Patcher_Destroy(scePadReadStateExtPatcher);
        free(scePadReadStateExtPatcher);
        scePadReadStateExtPatcher = NULL;
    }

    final_printf("[WWII CONTROL] Plugin unloaded.\n");

    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void* args)
{
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void* args)
{
    return 0;
}
