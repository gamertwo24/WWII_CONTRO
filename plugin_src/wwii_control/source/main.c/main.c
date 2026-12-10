
#include "plugin_common.h"
#include "Common.h"

attr_public const char *g_pluginName = "WWII_CONTROL";
attr_public const char *g_pluginDesc = "Call of Duty WWII Control";
attr_public const char *g_pluginAuth = "WWII CONTROL Project";
attr_public u32 g_pluginVersion = 0x00000100;

s32 attr_public plugin_load(s32 argc, const char* argv[])
{
    final_printf("[WWII CONTROL] Plugin loaded\n");
    boot_ver();
    return 0;
}

s32 attr_public plugin_unload(s32 argc, const char* argv[])
{
    final_printf("[WWII CONTROL] Plugin unloaded\n");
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
