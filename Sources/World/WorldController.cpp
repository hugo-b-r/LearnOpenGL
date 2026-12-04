#include "World/WorldController.h"
#include "Renderer/ChunkRenderer.h"
#include "Scene.h"
#include "World/Chunk.h"
#include "World/WorldQueueOperation.h"
// #include "ck/gmock.h"
#include <optional>
#include <spdlog/spdlog.h>

#ifdef TRACY_ENABLE
#include <tracy/Tracy.hpp>
#endif

WorldController::WorldController(World *w, ChunkRenderer *r, Game *g,
                                 int render_distance)
    : world(w), renderer(r), lastPlayerChunkPos(glm::ivec2(0, 0)),
      chunkWidth(2 * (render_distance + 1) + 1), game(g) {
        // init world by loading a lot of chunks and tell I need them
}

WorldController::~WorldController() {}

void WorldController::perFrameControl(glm::ivec2 new_player_pos) {
        // check if player pos moved
        // if so move the world accordingly

        #ifdef TRACY_ENABLE
        ZoneScoped;
        #endif
        for (int i = 0; i < number_chunks_to_delete_at_a_time; ++i) {
                renderer->doOneQueuedChunkRemovalIfNeeded();
        }

        if (new_player_pos != lastPlayerChunkPos) {
                spdlog::debug("moving world hehe !");
                moveWorld(new_player_pos);
        }

        meshes_to_reload_lock.lock();
        if (meshes_to_reload.size() > 0) {
                reloadOneMeshOnGpu();
        }
        if (meshes_to_reload.size() > 0) {
                reloadOneMeshOnGpu();
        }
        if (meshes_to_reload.size() > 0) {
                reloadOneMeshOnGpu();
        }

        meshes_to_reload_lock.unlock();

        meshes_to_load_lock.lock();
        for (int i = 0; i < 10; i++) {
                if (meshes_to_load.size() > 0) {
                        loadOneMeshOnGpu();
                }
        }
        meshes_to_load_lock.unlock();
}


// void WorldController::removeChunkFromGPU(glm::ivec2 abs_pos) {
//         chunk_properties_lock.lock();
//         chunk_properties[abs_pos].in_renderer = false;
//         if (chunk_properties[abs_pos].in_world == false) {
//                 chunk_properties.erase(abs_pos);
//         }
//         chunk_properties_lock.unlock();
//         renderer->sendCommandToRemoveChunk(abs_pos);
// }

void WorldController::moveWorld(glm::ivec2 new_player_pos) {
        int loaded_dist = game->configuration.renderDistance + 1;
        int render_dist = game->configuration.renderDistance;

        std::vector<glm::ivec2> to_remove_gpu = {};
        std::vector<glm::ivec2> to_remove_world = {};
        std::vector<glm::ivec2> to_add_gpu = {};
        std::vector<glm::ivec2> to_add_world = {};
        // world->chunk_map_locker.lock();
        chunk_properties_lock.lock();

        // remove outdated chunks
        //
        for (auto it = chunk_properties.begin(); it != chunk_properties.end();
             ++it) {
                int i = it->first.x;
                int j = it->first.y;
                int diff_x = abs(i - new_player_pos.x);
                int diff_y = abs(j - new_player_pos.y);
                if (!(diff_y <= render_dist && diff_x <= render_dist)) {
                        // std::cout << "heho la !" << std::endl;
                        auto pos = glm::ivec2(i, j);
                        if (it->second.state ==
                            ChunkState::LOADED_IN_WORLD_IN_GPU) {
                                to_remove_gpu.push_back(pos);
                                // requestRemoveChunkGPU(pos, false);
                        }
                        // removeChunkFromGPU(pos);
                        if (!(diff_y <= loaded_dist && diff_x <= loaded_dist)) {
                                if (it->second.state ==
                                    ChunkState::LOADED_IN_WORLD) {
                                        to_remove_world.push_back(pos);
                                        // requestRemoveChunkWorld(pos, false);
                                        // removeChunkFromWorld(pos);
                                }
                        }
                }
        }
        // world->chunk_map_locker.unlock();

        // add new ones
        for (int i = new_player_pos.x - loaded_dist;
             i <= new_player_pos.x + loaded_dist; ++i) {

                for (int j = new_player_pos.y - loaded_dist;
                     j <= new_player_pos.y + loaded_dist; ++j) {

                        auto pos = glm::ivec2(i, j);

                        if (!chunk_properties.contains(pos) ||
                            chunk_properties[pos].state ==
                                ChunkState::NOSTATE) {
                                to_add_world.push_back(pos);
                                // requestLoadChunkWorld(pos, false);

                        }
                        // if (!world->isChunkLoaded(pos))
                        //         game->thread_pool_manager->pushBackOperation(
                        //             WorldQueueOperation(
                        //                 pos, WldQOperationType::
                        //                          LoadOrGenerateThenMesh));

                        spdlog::debug("send task to create mesh at {} : {}", i,
                                      j);

                        int diff_x = abs(i - new_player_pos.x);
                        int diff_y = abs(j - new_player_pos.y);
                        if ((diff_y <= render_dist && diff_x <= render_dist)) {
                                // if (!isChunkLoaded(pos, false)) {
                                //         spdlog::info("pos : {}  {}", pos.x,
                                //                      pos.y);
                                // }
                                if (!chunk_properties.contains(pos) ||
                                    chunk_properties[pos].state ==
                                        ChunkState::LOADED_IN_WORLD) {
                                        // requestLoadChunkGPU(pos, false);
                                        to_add_gpu.push_back(pos);
                                }
                        }
                        // if (world->isChunkLoaded(pos) &&
                        //     !renderer->isChunkInRenderer(pos)) {
                        //         spdlog::debug("add to create mesh");
                        //         game->thread_pool_manager->pushBackOperation(
                        //             WorldQueueOperation(
                        //                 pos, WldQOperationType::CreateMesh));
                        // }
                }
        }
        lastPlayerChunkPos = new_player_pos;
        chunk_properties_lock.unlock();
        for (auto it = to_add_gpu.begin(); it != to_add_gpu.end(); ++it) {
                requestLoadChunkGPU(*it);
        }
        for (auto it = to_add_world.begin(); it != to_add_world.end(); ++it) {
                requestLoadChunkWorld(*it);
        }
        for (auto it = to_remove_gpu.begin(); it != to_remove_gpu.end(); ++it) {
                requestRemoveChunkGPU(*it);
        }
        for (auto it = to_remove_world.begin(); it != to_remove_world.end(); ++it) {
                requestRemoveChunkWorld(*it);
        }

        
}

void WorldController::loadOneMeshOnGpu() {

        // meshes_to_load_lock.lock();
        MeshToLoadBundle &meshB = meshes_to_load.front();
        meshes_to_load.pop();
        // meshes_to_load_lock.unlock();

        chunk_properties_lock.lock();
        if (chunk_properties.contains(meshB.abs_pos) &&
            chunk_properties.at(meshB.abs_pos).state ==
                ChunkState::LOADED_IN_WORLD) {
                chunk_properties_lock.unlock();
                renderer->addChunkToRender(meshB.abs_pos, meshB.bounding_box,
                                           meshB.ptr);
        } else {
                delete meshB.ptr;
                chunk_properties_lock.unlock();
                chunk_properties[meshB.abs_pos].is_chunk_queued = false;
        }
}

void WorldController::reloadOneMeshOnGpu() {
        // meshes_to_reload_lock.lock();

        MeshToLoadBundle &meshB = meshes_to_reload.front();
        meshes_to_reload.pop();

        // meshes_to_reload_lock.unlock();

        renderer->replaceChunkToRender(meshB.abs_pos, meshB.bounding_box,
                                       meshB.ptr);
}

void WorldController::finishedCreatingChunkDataCallback(
    std::shared_ptr<Chunk> chunk) {
        world->loadChunk(chunk);
}

void WorldController::finishedRebuildingChunkForReload(
    std::shared_ptr<Chunk> chunk) {

        world->reloadChunk(chunk);
        // game->thread_pool_manager->pushBackOperation(WorldQueueOperation(
        //     chunk.get()->getChunkPos(), WldQOperationType::RecreateMesh));
}

void WorldController::addChunkToReload(glm::ivec2 chunk_pos) {

        game->thread_pool_manager->pushBackOperation(
            WorldQueueOperation(chunk_pos, WldQOperationType::ReloadThenMesh));
}

void WorldController::addMeshToLoadJob(glm::ivec2 abs_pos, Mesh *mesh,
                                       AABB bounding_box) {
        meshes_to_load_lock.lock();
        meshes_to_load.emplace(MeshToLoadBundle(mesh, abs_pos, bounding_box));
        meshes_to_load_lock.unlock();
}

void WorldController::addMeshToReloadJob(glm::ivec2 abs_pos, Mesh *mesh,
                                         AABB bounding_box) {
        meshes_to_reload_lock.lock();
        meshes_to_reload.emplace(MeshToLoadBundle(mesh, abs_pos, bounding_box));
        meshes_to_reload_lock.unlock();

        chunk_properties_lock.lock();
        chunk_properties[abs_pos].is_chunk_queued = false;
        chunk_properties[abs_pos].state = ChunkState::LOADED_IN_WORLD_IN_GPU;
        chunk_properties[abs_pos].requested_next_step = std::nullopt;
        chunk_properties_lock.unlock();
}

void WorldController::initialLoad(
    WorldParallelOperationsManager *thread_pool_manager) {
        spdlog::debug("Starting to load the world...");
        // load all the chunks in a default state
        int worldLimits = game->configuration.renderDistance + 1;

        for (int y = -worldLimits; y <= worldLimits; ++y) {
                glm::ivec2 chunk_pos = glm::ivec2(0 + lastPlayerChunkPos.x,
                                                  y + lastPlayerChunkPos.y);
                spdlog::debug("pshed {} {}", 0 + lastPlayerChunkPos.x,
                              y + lastPlayerChunkPos.y);
                requestLoadChunkWorld(chunk_pos);
                if (abs(y) <= worldLimits - 1) {
                        requestLoadChunkGPU(chunk_pos);
                }
                // thread_pool_manager->pushBackOperation(WorldQueueOperation(
                //     chunk_pos, WldQOperationType::LoadOrGenerate));
        }

        for (int x = 1; x <= worldLimits; ++x) {
                for (int y = -worldLimits; y <= worldLimits; ++y) {
                        glm::ivec2 chunk_pos = glm::ivec2(
                            x + lastPlayerChunkPos.x, y + lastPlayerChunkPos.y);

                        requestLoadChunkWorld(chunk_pos);
                        if (x <= worldLimits - 1 && abs(y) <= worldLimits - 1) {
                                requestLoadChunkGPU(chunk_pos);
                        }
                        spdlog::debug("pshed {} {}", x + lastPlayerChunkPos.x,
                                      y + lastPlayerChunkPos.y);

                        chunk_pos = glm::ivec2(-x + lastPlayerChunkPos.x,
                                               y + lastPlayerChunkPos.y);

                        requestLoadChunkWorld(chunk_pos);
                        if (x <= worldLimits - 1 && abs(y) <= worldLimits - 1) {
                                requestLoadChunkGPU(chunk_pos);
                        }
                        spdlog::debug("pshed {} {}", -x + lastPlayerChunkPos.x,
                                      y + lastPlayerChunkPos.y);
                }
        }
        spdlog::debug("Finished loading the world");
}

// void WorldController::addNeighborsToLoad(glm::ivec2 chunk_pos) {
//  for (const auto &key : {
//                  chunk_pos + glm::ivec2(1, 0),
//                  chunk_pos + glm::ivec2(-1, 0),
//                  chunk_pos + glm::ivec2(0, 1),
//                  chunk_pos + glm::ivec2(0, -1),
//              }) {
//                 if (chunk_properties.contains(key) &&
//                     !chunk_properties.at(key).in_renderer &&
//                     chunk_properties.at(key).in_world) {
//                         game->thread_pool_manager->pushBackOperation(
//                             WorldQueueOperation(key,
//                                                 WldQOperationType::CreateMesh));
//                 }
//         }
// }


void WorldController::decideWhatToDoForChunkAfterJob(ChunkState current_state,
                                                     ChunkState requested_state,
                                                     glm::ivec2 abs_pos) {

        switch (requested_state) {
        case ChunkState::LOADED_IN_WORLD:
                switch (current_state) {
                case ChunkState::NOSTATE:
                        requestLoadChunkWorld(abs_pos);
                        break;
                case ChunkState::LOADED_IN_WORLD:
                        // do nothing because it is already the case
                        break;
                case ChunkState::LOADED_IN_WORLD_IN_GPU:
                        requestRemoveChunkGPU(abs_pos);
                default:

                        break;
                }
                break;
        case ChunkState::NOSTATE:
                switch (current_state) {
                case ChunkState::NOSTATE:
                        // do nothing
                        break;
                case ChunkState::LOADED_IN_WORLD:
                        requestRemoveChunkWorld(abs_pos);
                        break;
                case ChunkState::LOADED_IN_WORLD_IN_GPU:
                        // but there is need to propagate and continue until
                        // fully removed...
                        requestRemoveChunkGPU(abs_pos);
                default:
                        break;
                }
                break;
        case ChunkState::LOADED_IN_WORLD_IN_GPU:
                switch (current_state) {
                case ChunkState::NOSTATE:
                        // there is a need to propagate to fully load into the
                        // world
                        requestLoadChunkWorld(abs_pos);
                        break;
                case ChunkState::LOADED_IN_WORLD:
                        requestLoadChunkGPU(abs_pos);
                        break;
                case ChunkState::LOADED_IN_WORLD_IN_GPU:
                        // do nothing
                default:
                        break;
                }
                break;
        default:
                break;
        }
}




void WorldController::removedChunkGPUCallback(glm::ivec2 abs_pos) {
        chunk_properties_lock.lock();
        chunk_properties[abs_pos].is_chunk_queued = false;
        chunk_properties[abs_pos].state = ChunkState::LOADED_IN_WORLD;
        // chunk_properties_lock.unlock();
        if (chunk_properties[abs_pos].requested_next_step.has_value()) {

                auto current_state = chunk_properties[abs_pos].state;
                auto requested_state =
                    chunk_properties[abs_pos].requested_next_step.value();

                chunk_properties_lock.unlock();
                decideWhatToDoForChunkAfterJob(current_state, requested_state,
                                               abs_pos);
        } else {
                chunk_properties[abs_pos].is_chunk_queued = false;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;

                chunk_properties_lock.unlock();
        }
}

void WorldController::removedChunkWorldCallback(glm::ivec2 abs_pos) {

        // already locked by caller
        // chunk_properties_lock.lock();
        // chunk_properties_lock.unlock();

        chunk_properties[abs_pos].state = ChunkState::NOSTATE;
        if (chunk_properties[abs_pos].requested_next_step.has_value()) {

                auto current_state = chunk_properties[abs_pos].state;
                auto requested_state =
                    chunk_properties[abs_pos].requested_next_step.value();

                chunk_properties_lock.unlock();
                decideWhatToDoForChunkAfterJob(current_state, requested_state,
                                               abs_pos);
                chunk_properties_lock.lock();
        } else {
                chunk_properties.erase(abs_pos);
        }
}

void WorldController::addedChunkGPUCallback(glm::ivec2 abs_pos) {
        chunk_properties_lock.lock();
        chunk_properties[abs_pos].is_chunk_queued = false;
        chunk_properties[abs_pos].state = ChunkState::LOADED_IN_WORLD_IN_GPU;
        // chunk_properties_lock.unlock();
        if (chunk_properties[abs_pos].requested_next_step.has_value()) {

                auto current_state = chunk_properties[abs_pos].state;
                auto requested_state =
                    chunk_properties[abs_pos].requested_next_step.value();
                chunk_properties[abs_pos].requested_next_step = std::nullopt;

                chunk_properties_lock.unlock();
                decideWhatToDoForChunkAfterJob(current_state, requested_state,
                                               abs_pos);
        } else {

                chunk_properties[abs_pos].is_chunk_queued = false;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;
                chunk_properties_lock.unlock();
        }
}
void WorldController::addedChunkWorldCallback(glm::ivec2 abs_pos) {
        chunk_properties_lock.lock();
        chunk_properties[abs_pos].is_chunk_queued = false;
        chunk_properties[abs_pos].state = ChunkState::LOADED_IN_WORLD;
        if (chunk_properties[abs_pos].requested_next_step.has_value()) {

                auto current_state = chunk_properties[abs_pos].state;
                auto requested_state =
                    chunk_properties[abs_pos].requested_next_step.value();
                chunk_properties[abs_pos].requested_next_step = std::nullopt;

                chunk_properties_lock.unlock();
                decideWhatToDoForChunkAfterJob(current_state, requested_state,
                                               abs_pos);
        } else {
                chunk_properties[abs_pos].is_chunk_queued = false;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;

                chunk_properties_lock.unlock();
        }
}

void WorldController::reloadedChunkWorldCallback(glm::ivec2 abs_pos) {
        requestReloadChunkGPU(abs_pos);
}

void WorldController::reloadedChunkGPUCallback(glm::ivec2 abs_pos) {
        chunk_properties_lock.lock();
        chunk_properties[abs_pos].is_chunk_queued = false;
        chunk_properties[abs_pos].state = ChunkState::LOADED_IN_WORLD_IN_GPU;
        // chunk_properties_lock.unlock();
        if (chunk_properties[abs_pos].requested_next_step.has_value()) {

                auto current_state = chunk_properties[abs_pos].state;
                auto requested_state =
                    chunk_properties[abs_pos].requested_next_step.value();
                chunk_properties[abs_pos].requested_next_step = std::nullopt;

                chunk_properties_lock.unlock();
                decideWhatToDoForChunkAfterJob(current_state, requested_state,
                                               abs_pos);
        } else {
                chunk_properties[abs_pos].is_chunk_queued = false;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;
                chunk_properties_lock.unlock();
        }
}

void WorldController::requestRemoveChunkWorld(glm::ivec2 abs_pos, bool should_lock) {
        if (should_lock)
                chunk_properties_lock.lock();
        if (!chunk_properties[abs_pos].is_chunk_queued) {
                chunk_properties[abs_pos].is_chunk_queued = true;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;
                world->unloadChunk(abs_pos);
                if (should_lock)
                        chunk_properties_lock.unlock();
        } else {
                chunk_properties[abs_pos].requested_next_step =
                    ChunkState::NOSTATE;
                if (should_lock)
                        chunk_properties_lock.unlock();
        }
}

void WorldController::requestRemoveChunkGPU(glm::ivec2 abs_pos, bool should_lock) {
        if (should_lock)
                chunk_properties_lock.lock();
        if (!chunk_properties[abs_pos].is_chunk_queued) {
                chunk_properties[abs_pos].is_chunk_queued = true;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;
                renderer->sendCommandToRemoveChunk(abs_pos);
        } else {
                // if willing to go down, we keep the state to go to not loaded
                if (chunk_properties[abs_pos].requested_next_step.has_value() &&
                    chunk_properties[abs_pos].requested_next_step.value() !=
                        ChunkState::NOSTATE) {
                        chunk_properties[abs_pos].requested_next_step =
                            ChunkState::LOADED_IN_WORLD;
                }
        }
        if (should_lock)
                chunk_properties_lock.unlock();
}

void WorldController::requestLoadChunkWorld(glm::ivec2 abs_pos, bool should_lock) {
        if (should_lock)
                chunk_properties_lock.lock();
        if (!chunk_properties.contains(abs_pos)) {
                chunk_properties[abs_pos] = {
                    ChunkState::NOSTATE, std::nullopt, false};
        }
        if (!chunk_properties[abs_pos].is_chunk_queued &&
            chunk_properties[abs_pos].state == ChunkState::NOSTATE) {
                chunk_properties[abs_pos].is_chunk_queued = true;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;
                game->thread_pool_manager->pushBackOperation(
                    WorldQueueOperation(abs_pos,
                                        WldQOperationType::LoadOrGenerate));
        } else {
                // if in fact is a step to
                if (chunk_properties[abs_pos].requested_next_step.has_value() &&
                    chunk_properties[abs_pos].requested_next_step.value() !=
                        ChunkState::LOADED_IN_WORLD_IN_GPU) {
                        chunk_properties[abs_pos].requested_next_step.value() =
                            ChunkState::LOADED_IN_WORLD;
                }
        }
        if (should_lock)
                chunk_properties_lock.unlock();
}

void WorldController::requestLoadChunkGPU(glm::ivec2 abs_pos, bool should_lock) {
        if (should_lock)
                chunk_properties_lock.lock();
        if (!chunk_properties[abs_pos].is_chunk_queued &&
            chunk_properties[abs_pos].state == ChunkState::LOADED_IN_WORLD) {
                chunk_properties[abs_pos].is_chunk_queued = true;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;
                game->thread_pool_manager->pushBackOperation(
                    WorldQueueOperation(abs_pos,
                                        WldQOperationType::CreateMesh));
        } else {
                chunk_properties[abs_pos].requested_next_step =
                    ChunkState::LOADED_IN_WORLD_IN_GPU;
        }
        if (should_lock)
                chunk_properties_lock.unlock();
}

void WorldController::setChunkUnderWork(glm::ivec2 abs_pos) {
        chunk_properties_lock.lock();
        chunk_properties[abs_pos].is_chunk_queued = true;
        chunk_properties_lock.unlock();
}

void WorldController::requestReloadChunkGPU(glm::ivec2 abs_pos, bool should_lock) {
        if (should_lock)
                chunk_properties_lock.lock();
        chunk_properties[abs_pos].is_chunk_queued = true;
                chunk_properties[abs_pos].requested_next_step = std::nullopt;
        chunk_properties[abs_pos].state = ChunkState::LOADED_IN_WORLD_IN_GPU;
        if (should_lock)
                chunk_properties_lock.unlock();

        game->thread_pool_manager->pushBackOperation(
            WorldQueueOperation(abs_pos, WldQOperationType::RecreateMesh));
}

void WorldController::addOperationBackAsCantFinishNow(
    WorldQueueOperation operation) {
        int diff_x = abs(lastPlayerChunkPos.x - operation.abs_pos.x);
        int diff_y = abs(lastPlayerChunkPos.y - operation.abs_pos.y);
        int render_dist = game->configuration.renderDistance;
        // spdlog::info("added operation back for pos : {}, diffx {}, diffy {}",
                     // operation.debugStr(), diff_x, diff_y);
        if (diff_x <= render_dist && diff_y <= render_dist) {

                game->thread_pool_manager->pushBackOperation(operation);
        } else {
                chunk_properties_lock.lock();
                chunk_properties[operation.abs_pos].is_chunk_queued = false;
                chunk_properties[operation.abs_pos].requested_next_step = std::nullopt;
                if (operation.type == WldQOperationType::CreateMesh) {
                        chunk_properties[operation.abs_pos].state = ChunkState::LOADED_IN_WORLD;
                } else {
                        // that was a reload
                        chunk_properties[operation.abs_pos].state = ChunkState::LOADED_IN_WORLD_IN_GPU;
                        
                }
                chunk_properties_lock.unlock();
        }
}

bool WorldController::isChunkLoaded(glm::ivec2 abs_pos, bool should_lock) {
        // return false;
        if (should_lock)
                chunk_properties_lock.lock();
        bool res = false;
        if (chunk_properties.contains(abs_pos)) {
                res = chunk_properties[abs_pos].state != ChunkState::NOSTATE;
        }
        if (should_lock)
                chunk_properties_lock.unlock();
        return res;
}

bool WorldController::isChunkLoadedGPU(glm::ivec2 abs_pos) {
        chunk_properties_lock.lock();

        bool res = false;

        if (chunk_properties.contains(abs_pos)) {
                res = chunk_properties[abs_pos].state == ChunkState::LOADED_IN_WORLD_IN_GPU;
        }
        
        chunk_properties_lock.unlock();

        return res;
}
