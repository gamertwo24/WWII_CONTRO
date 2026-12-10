
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>

#include <orbis/Pad.h>
#include <orbis/UserService.h>

#include "plugin_common.h"

attr_public const char *g_pluginName = "WWII_CONTROL";
attr_public const char *g_pluginDesc = "Call of Duty WWII";
attr_public const char *g_pluginAuth = "WWII CONTROL Project";
attr_public uint32_t g_pluginVersion = 0x00000101;

static volatile bool g_running = false;
static bool g_menu_open = false;
static OrbisPthread g_input_thread;

static int32_t get_pad_handle(void)
{
    int32_t user_id = 0;
    OrbisUserServiceInitializeParams param = {0};
    param.priority = ORBIS_KERNEL_PRIO_FIFO_LOWEST;

    sceUserServiceInitialize(&param);

    if (sceUserServiceGetInitialUser(&user_id) < 0)
        return 0;

    int32_t handle = scePadOpen(user_id, 0, 0, 0);

    if (handle == ORBIS_PAD_ERROR_ALREADY_OPENED)
        handle = scePadGetHandle(user_id, 0, 0);

    return handle > 0 ? handle : 0;
}

static void *input_thread(void *args)
{
    (void)args;

    int32_t ret = scePadInit();

    if (ret < 0)
    {
        NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL: Pad init failed");
        g_running = false;
        return NULL;
    }

    int32_t handle = get_pad_handle();

    if (handle <= 0)
    {
        NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL: Controller not found");
        g_running = false;
        return NULL;
    }

    bool previous = false;
    OrbisPadData data = {0};

    while (g_running)
    {
        ret = scePadReadState(handle, &data);

        if (ret == 0 && data.connected)
        {
            bool pressed =
                (data.buttons & ORBIS_PAD_BUTTON_L1) &&
                (data.buttons & ORBIS_PAD_BUTTON_R1);

            if (pressed && !previous)
            {
                g_menu_open = !g_menu_open;

                if (g_menu_open)
                    NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL: Menu opened");
                else
                    NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL: Menu closed");
            }

            previous = pressed;
        }

        sceKernelUsleep(100000);
    }

    return NULL;
}

int32_t attr_public plugin_load(int32_t argc, const char* argv[])
{
    (void)argc;
    (void)argv;

    final_printf("[WWII CONTROL] Plugin started.\n");
    NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL loaded");

    g_menu_open = false;
    g_running = true;

    int32_t ret = scePthreadCreate(
        &g_input_thread,
        NULL,
        input_thread,
        NULL,
        "WWII_CONTROL_INPUT"
    );

    if (ret != 0)
    {
        g_running = false;
        NotifyStatic(TEX_ICON_SYSTEM, "WWII CONTROL: Thread failed");
        return -1;
    }

    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[])
{
    (void)argc;
    (void)argv;

    g_running = false;
    scePthreadJoin(g_input_thread, NULL);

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
