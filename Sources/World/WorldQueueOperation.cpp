#include <memory>
#include <spdlog/spdlog.h>

#include "Mesh.h"
#include "World/ChunkMeshCreator.h"

#include "Chunk.h"
#include "Renderer/ChunkRenderer.h"
#include "World/World.h"
#include "World/WorldGenerator.h"
#include "WorldQueueOperation.h"

using namespace std::chrono_literals;

WorldQueueOperation::WorldQueueOperation(glm::ivec2 absolute_pos,
                                         WldQOperationType type)
    : abs_pos(absolute_pos), type(type) {}

// empty destructor as no emory management
WorldQueueOperation::~WorldQueueOperation() {}

// exeuctes the operations of the type
void WorldQueueOperation::execute(WorldController &world_controller) {
        switch (type) {
        case WldQOperationType::LoadOrGenerate:
                return executeLoadOrGenerate(world_controller);
                break;
        case WldQOperationType::LoadOrGenerateThenMesh:
                return executeLoadOrGenerate(world_controller);
                // executeCreateMesh(world_controller);
                break;
        case WldQOperationType::CreateMesh:
                return executeCreateMesh(world_controller);
                break;
        case WldQOperationType::RecreateMesh:
                return executeRecreateMesh(world_controller);
                break;
        case WldQOperationType::ReloadThenMesh:
                return executeReloadThenMesh(world_controller);
                break;
        }
        spdlog::info("end of execution !, type : {}", (int)type);
}

// create a chunk data
void WorldQueueOperation::executeLoadOrGenerate(
    WorldController &world_controller) {

        std::shared_ptr<Chunk> c = std::make_shared<Chunk>(Chunk(abs_pos));

        WorldGenerator::buildChunk(*c.get(), *world_controller.world);
        world_controller.finishedCreatingChunkDataCallback(c);
}

/// create the mesh for an existing chunk
void WorldQueueOperation::executeCreateMesh(WorldController &world_controller) {
        // std::this_thread::sleep_for(1000ms);
        auto l_chunk_res = world_controller.world->getAbsoluteChunkAt(abs_pos);
        if (l_chunk_res.has_value()) { // should normally but hey let's check
                Mesh *m = new Mesh();
                ChunkMeshCreator builder(
                    *l_chunk_res.value().get(),
                    world_controller.renderer->texture.FactorHeight(),
                    *world_controller.world, m);

                if (builder.buildMesh()) {
                        l_chunk_res.value().get()->createBoundingBox();
                        AABB bounding_box =
                            l_chunk_res.value().get()->getBoundingBox();
                        world_controller.addMeshToLoadJob(abs_pos, m,
                                                          bounding_box);
                } else {
                        // now we need to add back to the queue
                        //
                        delete m;
                        world_controller.addOperationBackAsCantFinishNow(
                            WorldQueueOperation(abs_pos,
                                                WldQOperationType::CreateMesh));
                }
        }
}

/// create the mesh for an existing chunk
void WorldQueueOperation::executeRecreateMesh(
    WorldController &world_controller) {
        // std::this_thread::sleep_for(1000ms);
        auto l_chunk_res = world_controller.world->getAbsoluteChunkAt(abs_pos);
        if (l_chunk_res.has_value()) { // should normally but hey let's check
                Mesh *m = new Mesh();
                ChunkMeshCreator builder(
                    *l_chunk_res.value().get(),
                    world_controller.renderer->texture.FactorHeight(),
                    *world_controller.world, m);

                if (builder.buildMesh()) {
                        l_chunk_res.value().get()->createBoundingBox();
                        AABB bounding_box =
                            l_chunk_res.value().get()->getBoundingBox();
                        world_controller.addMeshToReloadJob(abs_pos, m,
                                                            bounding_box);
                } else {
                        // now we need to add back to the queue
                        delete m;
                        world_controller.addOperationBackAsCantFinishNow(
                            WorldQueueOperation(abs_pos,
                                                WldQOperationType::RecreateMesh));
                }
        }
}

/// create an existing chunk, then relaunch
void WorldQueueOperation::executeReloadThenMesh(
    WorldController &world_controller) {

        // build the new chunk
        auto res_from_world =
            world_controller.world->buildNextChunkFor(abs_pos);
        // spdlog::info("rebuilt chunk !");
        std::shared_ptr<Chunk> res =
            res_from_world.has_value()
                ? res_from_world.value()
                : std::make_shared<Chunk>(Chunk(abs_pos));
        if (!res_from_world.has_value()) {
                WorldGenerator::buildChunk(*res, *world_controller.world);
        }
        spdlog::info("rebuilt chunk !");

        world_controller.finishedRebuildingChunkForReload(res);
        spdlog::info("job reload added");
}

std::string WorldQueueOperation::debugStr() {
        std::string type_str;
        switch (type) {
                case WldQOperationType::CreateMesh:
                        type_str = "CreateMesh";
                        break;
                case WldQOperationType::LoadOrGenerateThenMesh:
                        type_str = "LoadOrGenerateThenMesh";
                        break;
                case WldQOperationType::ReloadThenMesh:
                        type_str = "ReloadThenMesh";
                        break;
                case WldQOperationType::RecreateMesh:
                        type_str = "RecreateMesh";
                        break;
                case WldQOperationType::LoadOrGenerate:
                        type_str = "LoadOrGenerate";
                        break;
        }
        return std::format("{} {} {}", abs_pos.x, abs_pos.y, type_str);
}
