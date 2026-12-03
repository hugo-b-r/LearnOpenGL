#include "DebugInfos.h"

#include "Scene.h"

#include <GLFW/glfw3.h>

#include "../deps/imgui/imgui.h"

#include "../deps/imgui/backends/imgui_impl_glfw.h"
#include "../deps/imgui/backends/imgui_impl_opengl3.h"
#include "../deps/implot/implot.h"
#include "World/Chunk.h"
#include "World/WorldController.h"
#include "utils.h"
#include <spdlog/spdlog.h>

constexpr float title_size = 1.5f;

DebugInfos::DebugInfos(GLFWwindow *window, Game &s)
    : lastFrameTime((float)glfwGetTime()),
      framerates_values(NB_VALUES_FRAMERATE, 0),
      framerates_times(NB_VALUES_FRAMERATE, lastFrameTime), show_fr_plot(false),
      drawnChunks(0), m_scene(s) {

        checkColTerrain = m_scene.configuration.getCheckCollisions();
        oldCheckColTerrain = checkColTerrain;

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO &io = ImGui::GetIO();
        // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        // Enable Gamepad Controls
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
        io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

        // Setup Platform/Renderer backends
        ImGui_ImplGlfw_InitForOpenGL(
            window, true); // Second param install_callback=true will install
                           // GLFW callbacks and chain to existing ones.
        ImGui_ImplOpenGL3_Init();
        ImPlot::CreateContext();
}

DebugInfos::~DebugInfos() {}

void DebugInfos::initFrame() {
        float time = (float)glfwGetTime();
        framerate = 1.f / (time - lastFrameTime);
        if (time - time_last_framerate > FRAMERATE_TIME_INTERVAL &&
            show_fr_plot) {

                framerates_values.push_back(framerate);
                framerates_times.push_back(time);

                framerates_times.erase(framerates_times.begin());
                framerates_values.erase(framerates_values.begin());
                time_last_framerate = time;
        }
        lastFrameTime = time;
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
}

void DebugInfos::drawFrame(Game &scene) {

        drawFrameTime();

        ImGui::Separator();

        drawCamera();

        ImGui::Separator();

        drawRendering();

        ImGui::Separator();

        drawParametersEdit();

        ImGui::Separator();

        drawChunkStateLoaded();
        drawChunksWorldController();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        // No GUi Here
}

void DebugInfos::terminate() {
        ImPlot::DestroyContext();
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
}

void DebugInfos::updateDrawnChunks(int nb) { drawnChunks = nb; }

void DebugInfos::drawFrameTime() {

        ImGuiStyle &style = ImGui::GetStyle();

        ImGui::PushFont(NULL, style.FontSizeBase * title_size);
        ImGui::Text("General");
        ImGui::PopFont();
        ImGui::Text("FPS : %lf", framerate);

        ImGui::Separator();
        ImGui::PushFont(NULL, style.FontSizeBase * title_size);
        ImGui::Text("Frame time");
        ImGui::PopFont();
        ImGui::Checkbox("Show fps plot", &show_fr_plot);
        if (show_fr_plot) {
                if (ImPlot::BeginPlot("Line Plots")) {
                        ImPlot::SetupAxes("x", "y", ImPlotAxisFlags_AutoFit,
                                          ImPlotAxisFlags_AutoFit);
                        ImPlot::SetupAxesLimits(
                            framerates_times[0],
                            framerates_times[framerates_times.size() - 1], 0,
                            1000, 0);
                        ImPlot::PlotLine("f(x)", framerates_times.data(),
                                         framerates_values.data(),
                                         NB_VALUES_FRAMERATE);
                        ImPlot::EndPlot();
                }
        }
}

void DebugInfos::drawCamera() {

        ImGuiStyle &style = ImGui::GetStyle();
        ImGui::PushFont(NULL, style.FontSizeBase * title_size);
        ImGui::Text("Camera");
        ImGui::PopFont();

        ImGui::Text(m_scene.camera.debug_pos().c_str());
        ImGui::Text(m_scene.camera.debug_direction().c_str());
}

void DebugInfos::drawRendering() {

        ImGuiStyle &style = ImGui::GetStyle();
        ImGui::PushFont(NULL, style.FontSizeBase * title_size);
        ImGui::Text("Number of objects drawn:");
        ImGui::PopFont();

        ImGui::Text(
            std::format("Chunks : {} / {}", drawnChunks,
                        (m_scene.configuration.renderDistance * 2 + 1) *
                            (m_scene.configuration.renderDistance * 2 + 1))
                .c_str());
}

void DebugInfos::drawParametersEdit() {

        ImGui::Checkbox("Check collisions with terrain", &checkColTerrain);
        if (checkColTerrain != oldCheckColTerrain) {
                m_scene.updateCollisionWithTerrainCheck(checkColTerrain);
                oldCheckColTerrain = checkColTerrain;
        }
}

void DebugInfos::drawChunkStateLoaded() {

        if (!ImGui::CollapsingHeader("Debug world"))
                return;
        const std::string id_widget = "gridDebug";
        ImGui::PushID(id_widget.c_str());
        const int padding = 3;
        const int width = 10;
        const ImU32 yellow = IM_COL32(255, 255, 0, 255);
        const ImU32 red = IM_COL32(255, 0, 0, 255);
        const ImU32 blue = IM_COL32(0, 0, 255, 255);
        const ImU32 white = IM_COL32(255, 255, 255, 255);
        const ImU32 green = IM_COL32(0, 255, 0, 255);

        const int grid_half_size =
            (m_scene.configuration.renderDistance + 1) * (width + padding);

        ImDrawList *draw_list = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos();

        draw_list->AddText(
            ImVec2(p.x + (m_scene.configuration.renderDistance + 1) *
                             (width + padding),
                   p.y),
            white, "East");
        draw_list->AddText(
            ImVec2(p.x + (2 * (m_scene.configuration.renderDistance + 1) + 1) *
                             (width + padding),
                   p.y + grid_half_size),
            white, "North");
        p.y += 15;

        const glm::vec3 in_chunk_pos_player = fromGlobalToInChunkCoordinates(
            fromFloatToBlockCoordinates(m_scene.camera.position));
        const glm::ivec2 player_chunk_pos = fromBlockToChunkCoordinates(
            fromFloatToBlockCoordinates(m_scene.camera.position));

        draw_list->AddRectFilled(
            ImVec2(p.x, p.y),
            ImVec2(p.x + 2 * grid_half_size + width + padding,
                   p.y + 2 * grid_half_size + width + padding),
            IM_COL32(100, 100, 100, 255));

        m_scene.world.chunk_map_locker.lock();
        auto chunks = m_scene.world.chunks;

        for (auto it = chunks.begin(); it != chunks.end(); ++it) {
                int i = (it->first.x - player_chunk_pos.x) +
                        m_scene.configuration.renderDistance + 1;
                int j = (it->first.y - player_chunk_pos.y) +
                        m_scene.configuration.renderDistance + 1;
                draw_list->AddRectFilled(
                    ImVec2(p.x + (padding + width) * i,
                           p.y + (padding + width) * j),
                    ImVec2(p.x + width + (padding + width) * i,
                           p.y + width + (padding + width) * j),
                    yellow);
        }

        m_scene.world.chunk_map_locker.unlock();

        auto models = m_scene.renderer.models_for_render;
        for (auto it = models.begin(); it != models.end(); ++it) {
                int i = (it->pos.x - player_chunk_pos.x) +
                        m_scene.configuration.renderDistance + 1;
                int j = (it->pos.y - player_chunk_pos.y) +
                        m_scene.configuration.renderDistance + 1;
                draw_list->AddRectFilled(
                    ImVec2(p.x + (padding + width) * i,
                           p.y + (padding + width) * j),
                    ImVec2(p.x + width + (padding + width) * i,
                           p.y + width + (padding + width) * j),
                    green);
                ImGui::SetItemTooltip("coucou");

                // ImGui::PushStyleVar(ImGuai.StyleVar_ButtonTextAlign, 0.5,
                // 0.5) ImGui::Button(("x"), {128, 64});
        }
        // comute player pos on the screen
        const int player_pos_x_chunk_tile =
            (int)((float)in_chunk_pos_player.x / (float)CHUNK_WIDTH *
                  (float)width);
        const int player_pos_y_chunk_tile =
            (int)((float)in_chunk_pos_player.z / (float)CHUNK_LENGTH *
                  (float)width);
        const ImVec2 player_pos =
            ImVec2(p.x + grid_half_size + player_pos_x_chunk_tile,
                   p.y + grid_half_size + player_pos_y_chunk_tile);
        draw_list->AddCircleFilled(player_pos, 5, red);
        ImGui::SetCursorPos(ImVec2(p.x, p.y + 2 * grid_half_size + p.x));

        int stack_size = m_scene.thread_pool_manager->getNumberActionsInQueue();
        ImGui::Text(std::format("Size of to do list : {}", stack_size).c_str());

        m_scene.world_controller.meshes_to_load_lock.lock();
        const int models_to_load_on_gpu =
            m_scene.world_controller.meshes_to_load.size();
        m_scene.world_controller.meshes_to_load_lock.unlock();
        ImGui::Text(
            std::format("Size of render load list : {}", models_to_load_on_gpu)
                .c_str());

        ImGui::PopID();
        ImGui::SetItemTooltip("test");
        ImGui::Dummy({30, 30});
}

void DebugInfos::drawChunksWorldController() {
        if (!ImGui::CollapsingHeader("Debug World Controller content"))
                return;

        ImGui::PushID("debugGridWorldController");

        const int padding = 3;
        const int width = 10;
        const ImU32 yellow = IM_COL32(255, 255, 0, 255);
        const ImU32 red = IM_COL32(255, 0, 0, 255);
        const ImU32 blue = IM_COL32(0, 0, 255, 255);
        const ImU32 white = IM_COL32(255, 255, 255, 255);
        const ImU32 green = IM_COL32(0, 255, 0, 255);

        const int grid_half_size =
            (m_scene.configuration.renderDistance + 1) * (width + padding);

        ImDrawList *draw_list = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos();

        draw_list->AddText(
            ImVec2(p.x + (m_scene.configuration.renderDistance + 1) *
                             (width + padding),
                   p.y),
            white, "East");
        draw_list->AddText(
            ImVec2(p.x + (2 * (m_scene.configuration.renderDistance + 1) + 1) *
                             (width + padding),
                   p.y + grid_half_size),
            white, "North");
        p.y += 15;

        const glm::vec3 in_chunk_pos_player = fromGlobalToInChunkCoordinates(
            fromFloatToBlockCoordinates(m_scene.camera.position));
        const glm::ivec2 player_chunk_pos = fromBlockToChunkCoordinates(
            fromFloatToBlockCoordinates(m_scene.camera.position));

        draw_list->AddRectFilled(
            ImVec2(p.x, p.y),
            ImVec2(p.x + 2 * grid_half_size + width + padding,
                   p.y + 2 * grid_half_size + width + padding),
            IM_COL32(100, 100, 100, 255));

        m_scene.world_controller.chunk_properties_lock
            .lock(); // chunk_map_locker.lock();
        auto chunks = m_scene.world_controller.chunk_properties;

        for (auto it = chunks.begin(); it != chunks.end(); ++it) {
                int i = (it->first.x - player_chunk_pos.x) +
                        m_scene.configuration.renderDistance + 1;
                int j = (it->first.y - player_chunk_pos.y) +
                        m_scene.configuration.renderDistance + 1;
                ImU32 color_current_state;

                if (it->second.state == ChunkState::NOSTATE) {
                        color_current_state = red;
                }else if (it->second.state ==
                           ChunkState::LOADED_IN_WORLD_IN_GPU) {
                        color_current_state = green;
                }  else if (it->second.state == ChunkState::LOADED_IN_WORLD) {
                        color_current_state = yellow;
                } else {
                        color_current_state = blue;
                }

                ImU32 color_requested_state;
                if (!it->second.requested_next_step.has_value()) {
                        color_requested_state = green;
                } else if (it->second.requested_next_step.value() ==
                           ChunkState::LOADED_IN_WORLD_IN_GPU) {
                        color_requested_state = red;
                } else if (it->second.requested_next_step.value() ==
                           ChunkState::LOADED_IN_WORLD) {
                        color_requested_state = yellow;
                } else if (it->second.requested_next_step.value() ==
                           ChunkState::NOSTATE) {
                        color_requested_state = blue;
                } else {
                        color_requested_state = white;
                }

                ImU32 color_is_chunk_queued;
                if (it->second.is_chunk_queued) {
                        color_is_chunk_queued = white;
                } else {
                        color_is_chunk_queued = blue;
                }

                draw_list->AddRectFilled(
                    ImVec2(p.x + (padding + width) * i,
                           p.y + (padding + width) * j),
                    ImVec2(p.x + width / 3 + (padding + width) * i,
                           p.y + width + (padding + width) * j),
                    color_current_state

                );
                draw_list->AddRectFilled(
                    ImVec2(p.x + width / 3 + (padding + width) * i,
                           p.y + (padding + width) * j),
                    ImVec2(p.x + 2 * width/3 + (padding + width) * i,
                           p.y + width + (padding + width) * j),
                    color_requested_state

                );
                draw_list->AddRectFilled(
                    ImVec2(p.x + 2* width / 3 + (padding + width) * i,
                           p.y + (padding + width) * j),
                    ImVec2(p.x + width + (padding + width) * i,
                           p.y + width + (padding + width) * j),
                    color_is_chunk_queued

                );
        }

        m_scene.world_controller.chunk_properties_lock.unlock();

        // comute player pos on the screen
        const int player_pos_x_chunk_tile =
            (int)((float)in_chunk_pos_player.x / (float)CHUNK_WIDTH *
                  (float)width);
        const int player_pos_y_chunk_tile =
            (int)((float)in_chunk_pos_player.z / (float)CHUNK_LENGTH *
                  (float)width);
        const ImVec2 player_pos =
            ImVec2(p.x + grid_half_size + player_pos_x_chunk_tile,
                   p.y + grid_half_size + player_pos_y_chunk_tile);
        draw_list->AddCircleFilled(player_pos, 5, red);
        ImGui::SetCursorPos(ImVec2(p.x, p.y + 2 * grid_half_size + p.x));

        ImGui::Dummy({12, 12});

        ImGui::PopID();
}
