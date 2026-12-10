
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "plugin_common.h"

attr_public const char *g_pluginName = "WWII_CONTROL";
attr_public const char *g_pluginDesc = "Call of Duty WWII";
attr_public const char *g_pluginAuth = "WWII CONTROL Project";
attr_public uint32_t g_pluginVersion = 0x00000100;

int32_t attr_public plugin_load(int32_t argc, const char* argv[])
{
    final_printf("[WWII CONTROL] Plugin started.\n");

    char msg[128] = "WWII CONTROL loaded";
    NotifyStatic(TEX_ICON_SYSTEM, msg);

    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[])
{
    final_printf("[WWII CONTROL] Plugin unloaded.\n");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args)
{
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args)
{
    return 0;
}
