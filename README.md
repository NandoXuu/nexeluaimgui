# nEXE Lua/ImGui 0.1.0

Ponte de integração entre Lua 5.4 e a instância Dear ImGui já usada pelo `nx/gui` do nEXE.

**Objetivo:** escrever a interface em Lua sem criar uma segunda janela, um segundo contexto ImGui ou uma cópia separada do Dear ImGui.

## Como funciona

O host C/C++ do nEXE inicializa SDL2, OpenGL ES e cimgui normalmente. Depois cria um `lua_State`, registra a tabela global `ImGui` e carrega um script Lua. Durante cada frame, o host chama `nexe_lua_imgui_frame()` entre `igNewFrame()` e `igRender()`. As funções Lua chamam diretamente os símbolos `ig*` do cimgui já ligados ao executável.

```text
script Lua (update)
        |
        v
nexe_lua_imgui.c (Lua C API)
        |
        v
cimgui / Dear ImGui existente no nEXE GUI
        |
        v
SDL2 + OpenGL ES
```

## Exemplo

Veja `examples/main.lua`.

## Integração

Siga `docs/INTEGRACAO_TERMUX.md` para adicionar a ponte ao `nx/gui` e compilar no Termux.

## Requisitos

- Lua 5.4 com headers e biblioteca de desenvolvimento.
- O projeto `nx/gui` do nEXE, incluindo cimgui/ Dear ImGui já compilados no mesmo executável.
- SDL2, GLESv2 e Epoxy conforme o build original do nEXE GUI.

## Limites da versão 0.1.0

- A ponte é executada dentro do host `nx/gui`; não é um backend independente para qualquer programa Lua.
- O script é carregado uma vez e `update()` roda a cada frame.
- API inicial: Begin, End, Text, Button, SameLine, Separator, Checkbox, SliderFloat, InputText, SetNextWindowSize e GetTime.
- Não há hot reload, callbacks Lua assíncronos, binding de draw lists, tabelas de estilo ou docking API nesta versão.
- O código-fonte da ponte ainda precisa ser compilado junto do host GUI. Instalar o pacote CHEESE sozinho não modifica automaticamente o executável do nEXE.

## Licença

MIT para os arquivos originais desta ponte. Dear ImGui/cimgui mantêm suas próprias licenças no projeto nEXE.
