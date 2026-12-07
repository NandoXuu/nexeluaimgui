# Integração no nEXE GUI (Termux / Android ARM64)

Esta biblioteca **não cria outro contexto ImGui nem outra janela**. Ela registra funções Lua que chamam a API C do cimgui já inicializado pelo `nx/gui`.

## Dependências

No Termux:

```sh
pkg install lua54 pkg-config clang
```

Mantenha também as dependências já exigidas pelo nEXE GUI: SDL2, GLESv2 e Epoxy.

O pacote Lua do Termux pode expor o pkg-config como `lua5.4`. Confira:

```sh
pkg-config --cflags --libs lua5.4
```

Se o nome do módulo for diferente na instalação, ajuste `LUA_PKG` no build script do projeto.

## Arquivos

- `include/nexe_lua_imgui.h`
- `src/nexe_lua_imgui.c`
- `examples/main.lua`

Copie `include/` e `src/` para `nx/gui/` (ou ajuste os caminhos no build).

## Alterações em `nx/gui/src/main.c`

1. Inclua o header:

```c
#include "nexe_lua_imgui.h"
```

2. Declare o runtime global:

```c
static NexeLuaImGui *lua_ui = NULL;
```

3. Depois de `igCreateContext(NULL)` e da inicialização dos backends SDL2/OpenGL3, carregue o script:

```c
lua_ui = nexe_lua_imgui_create("examples/main.lua");
if (!lua_ui)
    fprintf(stderr, "Aviso: script Lua/ImGui não foi carregado.\n");
```

4. Dentro do loop principal, depois de `draw_interface()` e antes de `igRender()`:

```c
if (lua_ui)
    nexe_lua_imgui_frame(lua_ui);
```

5. Antes de `igDestroyContext(NULL)`, libere o runtime:

```c
nexe_lua_imgui_destroy(lua_ui);
lua_ui = NULL;
```

## Alterações em `nx/gui/build.sh`

- Adicione `-I"$SCRIPT_DIR/include"` ao comando que compila os fontes C.
- Compile `src/nexe_lua_imgui.c` como C11 para `build/nexe_lua_imgui.o` usando `pkg-config --cflags lua5.4` e os includes de `deps/cimgui`.
- Adicione `build/nexe_lua_imgui.o` ao link final.
- Adicione `$(pkg-config --cflags --libs lua5.4)` ao link final.

Exemplo do trecho de compilação C:

```sh
LUA_PKG=lua5.4
pkg-config --exists "$LUA_PKG" || {
    echo "Lua 5.4 development files não encontrados via pkg-config" >&2
    exit 1
}

clang -std=c11 -O2 \
  $(pkg-config --cflags "$LUA_PKG") \
  -I"$SCRIPT_DIR/include" -I"$ROOT" -I"$ROOT/imgui" \
  -c "$SCRIPT_DIR/src/nexe_lua_imgui.c" \
  -o "$BUILD/nexe_lua_imgui.o"
```

No link final, acrescente:

```sh
"$BUILD/nexe_lua_imgui.o" $(pkg-config --libs "$LUA_PKG")
```

A biblioteca C++ cimgui/ImGui continua sendo compilada e ligada pelo build original. A ponte Lua chama esses símbolos já presentes no mesmo executável.

## Ciclo de vida e regras

- `nexe_lua_imgui_create()` deve ser chamado depois da criação do contexto ImGui.
- `nexe_lua_imgui_frame()` deve ser chamado entre `igNewFrame()` e `igRender()` na mesma thread que possui o contexto ImGui.
- `nexe_lua_imgui_destroy()` deve ser chamado antes de destruir o contexto ImGui.
- `ImGui.Begin()` deve sempre ser pareado com `ImGui.End()`, mesmo quando `Begin()` retornar `false`.
- O callback global `update()` é chamado uma vez por frame.
- Erros em `update()` são impressos no stderr e desativam o callback para evitar spam a cada frame.
- Esta primeira versão abre as bibliotecas padrão Lua (`io`, `os`, `debug`, etc.). Carregue apenas scripts confiáveis. Não é um sandbox de segurança.

## API Lua disponível nesta versão

| Função | Uso | Retorno |
|---|---|---|
| `ImGui.Begin(title)` | Inicia janela | `visible` |
| `ImGui.End()` | Finaliza janela | — |
| `ImGui.Text(text)` | Texto simples | — |
| `ImGui.Button(label)` | Botão | `clicked` |
| `ImGui.SameLine(offset?, spacing?)` | Próximo item na mesma linha | — |
| `ImGui.Separator()` | Separador | — |
| `ImGui.Checkbox(label, value)` | Caixa de seleção | `changed, new_value` |
| `ImGui.SliderFloat(label, value, min, max)` | Slider float | `changed, new_value` |
| `ImGui.InputText(label, value)` | Campo de texto | `changed, new_value` |
| `ImGui.SetNextWindowSize(w, h)` | Tamanho inicial da próxima janela | — |
| `ImGui.GetTime()` | Tempo do contexto ImGui | segundos |

`InputText` usa um buffer temporário de 4096 bytes por chamada nesta versão.
