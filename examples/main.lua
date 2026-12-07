-- nEXE Lua + ImGui: este script é executado dentro da janela ImGui do nEXE.
-- update() é chamado uma vez por frame.

local clicks = 0
local enabled = true
local volume = 0.50
local nickname = "nEXE user"

function update()
    ImGui.SetNextWindowSize(420, 300)

    if ImGui.Begin("Lua dentro do nEXE") then
        ImGui.Text("Esta janela usa o Dear ImGui do próprio nEXE.")
        ImGui.Separator()

        if ImGui.Button("Clique aqui") then
            clicks = clicks + 1
        end
        ImGui.SameLine()
        ImGui.Text("Cliques: " .. clicks)

        local changed
        changed, enabled = ImGui.Checkbox("Ativado", enabled)
        changed, volume = ImGui.SliderFloat("Volume", volume, 0.0, 1.0)
        changed, nickname = ImGui.InputText("Nome", nickname)

        ImGui.Separator()
        ImGui.Text("Olá, " .. nickname .. "!")
        ImGui.Text("Tempo da sessão: " .. string.format("%.1f s", ImGui.GetTime()))
        ImGui.Text("Estado: " .. (enabled and "ativo" or "desativado"))
    end
    ImGui.End()
end
