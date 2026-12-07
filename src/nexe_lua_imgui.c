#include "nexe_lua_imgui.h"

#define CIMGUI_DEFINE_ENUMS_AND_STRUCTS
#include "cimgui.h"
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct NexeLuaImGui {
    lua_State *L;
    int disabled;
};

static int l_imgui_begin(lua_State *L) {
    const char *name = luaL_checkstring(L, 1);
    bool visible = igBegin(name, NULL, 0);
    lua_pushboolean(L, visible);
    return 1;
}

static int l_imgui_end(lua_State *L) {
    (void)L;
    igEnd();
    return 0;
}

static int l_imgui_text(lua_State *L) {
    const char *text = luaL_checkstring(L, 1);
    igTextUnformatted(text, NULL);
    return 0;
}

static int l_imgui_button(lua_State *L) {
    const char *label = luaL_checkstring(L, 1);
    lua_pushboolean(L, igButton(label, (ImVec2_c){0.0f, 0.0f}));
    return 1;
}

static int l_imgui_same_line(lua_State *L) {
    float offset = (float)luaL_optnumber(L, 1, 0.0);
    float spacing = (float)luaL_optnumber(L, 2, -1.0);
    igSameLine(offset, spacing);
    return 0;
}

static int l_imgui_separator(lua_State *L) {
    (void)L;
    igSeparator();
    return 0;
}

static int l_imgui_checkbox(lua_State *L) {
    const char *label = luaL_checkstring(L, 1);
    bool value = lua_toboolean(L, 2) != 0;
    bool changed = igCheckbox(label, &value);
    lua_pushboolean(L, changed);
    lua_pushboolean(L, value);
    return 2;
}

static int l_imgui_slider_float(lua_State *L) {
    const char *label = luaL_checkstring(L, 1);
    float value = (float)luaL_checknumber(L, 2);
    float min_value = (float)luaL_checknumber(L, 3);
    float max_value = (float)luaL_checknumber(L, 4);
    bool changed = igSliderFloat(label, &value, min_value, max_value, "%.3f", 0);
    lua_pushboolean(L, changed);
    lua_pushnumber(L, value);
    return 2;
}

static int l_imgui_input_text(lua_State *L) {
    const char *label = luaL_checkstring(L, 1);
    size_t input_len = 0;
    const char *input = luaL_optlstring(L, 2, "", &input_len);
    char buffer[4096];
    size_t copy_len = input_len < sizeof(buffer) - 1 ? input_len : sizeof(buffer) - 1;
    memcpy(buffer, input, copy_len);
    buffer[copy_len] = '\0';
    bool changed = igInputText(label, buffer, sizeof(buffer), 0, NULL, NULL);
    lua_pushboolean(L, changed);
    lua_pushstring(L, buffer);
    return 2;
}

static int l_imgui_set_next_window_size(lua_State *L) {
    float width = (float)luaL_checknumber(L, 1);
    float height = (float)luaL_checknumber(L, 2);
    igSetNextWindowSize((ImVec2_c){width, height}, ImGuiCond_FirstUseEver);
    return 0;
}

static int l_imgui_get_time(lua_State *L) {
    (void)L;
    lua_pushnumber(L, igGetTime());
    return 1;
}

static const luaL_Reg imgui_functions[] = {
    {"Begin", l_imgui_begin},
    {"End", l_imgui_end},
    {"Text", l_imgui_text},
    {"Button", l_imgui_button},
    {"SameLine", l_imgui_same_line},
    {"Separator", l_imgui_separator},
    {"Checkbox", l_imgui_checkbox},
    {"SliderFloat", l_imgui_slider_float},
    {"InputText", l_imgui_input_text},
    {"SetNextWindowSize", l_imgui_set_next_window_size},
    {"GetTime", l_imgui_get_time},
    {NULL, NULL}
};

static void register_imgui(lua_State *L) {
    luaL_newlib(L, imgui_functions);
    lua_setglobal(L, "ImGui");
}

NexeLuaImGui *nexe_lua_imgui_create(const char *script_path) {
    if (!script_path || !*script_path) {
        fprintf(stderr, "nEXE Lua/ImGui: caminho do script vazio.\n");
        return NULL;
    }

    NexeLuaImGui *runtime = (NexeLuaImGui *)calloc(1, sizeof(*runtime));
    if (!runtime) return NULL;

    runtime->L = luaL_newstate();
    if (!runtime->L) {
        fprintf(stderr, "nEXE Lua/ImGui: não foi possível criar lua_State.\n");
        free(runtime);
        return NULL;
    }

    /* Ambiente de script local de desenvolvimento: bibliotecas padrão Lua habilitadas. */
    luaL_openlibs(runtime->L);
    register_imgui(runtime->L);

    if (luaL_loadfile(runtime->L, script_path) != LUA_OK ||
        lua_pcall(runtime->L, 0, 0, 0) != LUA_OK) {
        fprintf(stderr, "nEXE Lua/ImGui: erro ao carregar '%s': %s\n",
                script_path, lua_tostring(runtime->L, -1));
        lua_close(runtime->L);
        free(runtime);
        return NULL;
    }

    return runtime;
}

int nexe_lua_imgui_frame(NexeLuaImGui *runtime) {
    if (!runtime || !runtime->L || runtime->disabled) return 0;

    lua_getglobal(runtime->L, "update");
    if (!lua_isfunction(runtime->L, -1)) {
        lua_pop(runtime->L, 1);
        return 0;
    }

    if (lua_pcall(runtime->L, 0, 0, 0) != LUA_OK) {
        fprintf(stderr, "nEXE Lua/ImGui: erro em update(): %s\n",
                lua_tostring(runtime->L, -1));
        lua_pop(runtime->L, 1);
        runtime->disabled = 1;
        return -1;
    }
    return 1;
}

void nexe_lua_imgui_destroy(NexeLuaImGui *runtime) {
    if (!runtime) return;
    if (runtime->L) lua_close(runtime->L);
    free(runtime);
}
