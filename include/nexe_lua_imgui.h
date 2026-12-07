#ifndef NEXE_LUA_IMGUI_H
#define NEXE_LUA_IMGUI_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct lua_State lua_State;
typedef struct NexeLuaImGui NexeLuaImGui;

/* Cria o estado Lua, registra a tabela global ImGui e carrega o script.
 * Retorna NULL em caso de erro. O contexto Dear ImGui deve estar ativo. */
NexeLuaImGui *nexe_lua_imgui_create(const char *script_path);

/* Executa a função global update() uma vez. Chamar entre igNewFrame() e igRender().
 * Retorna 1 se executou, 0 se não há callback, -1 se houve erro. */
int nexe_lua_imgui_frame(NexeLuaImGui *runtime);

/* Fecha o estado Lua e libera a estrutura. */
void nexe_lua_imgui_destroy(NexeLuaImGui *runtime);

#ifdef __cplusplus
}
#endif
#endif
