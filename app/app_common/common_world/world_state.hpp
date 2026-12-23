#pragma once 

#include "world_structures/foliage.hpp"

#include "../common_chunk/chunk.hpp"  // Line slightly edited by Claude Code. (Entry 52)

#include "../../../engine/engine_render/mesh.hpp"
#include "../../../engine/engine_utility/geometry.hpp"
#include "../../../engine/engine_utility/vector.hpp"

#include <map>
#include <optional>
#include <set>
#include <queue>
#include <vector>

enum class PlateRiverType {
    Default,
    Glacier,
    Source,
    Lake,
    Sea,
};

enum class PlateCraterType {
    Default,
    Complex,
};

struct PlateRiverSegmentData {
    Segment river_segment;  // upsteam point is point 1, downstream point is point 2
    PlateRiverType upstream_point_type = PlateRiverType::Default;
    PlateRiverType downstream_point_type = PlateRiverType::Default;
    float upstream_point_height = 0.0f;
    float downstream_point_height = 0.0f;
    std::uint8_t size = 1;
};

struct PlateCraterData {
    Point crater_point;
    PlateCraterType crater_type = PlateCraterType::Default;
    float radius = 0.0f;
    float depth = 0.0f;
    float rim_height = 0.0f;
};

struct LightQueueElement {
    Vector3I element_cube_world_position;
    std::uint8_t element_red_level;
    std::uint8_t element_green_level;
    std::uint8_t element_blue_level;
    std::uint8_t element_black_level;
    bool element_is_a_ray = false;
    bool element_is_surface = false;
};

struct DarkQueueElement {
    Vector3I element_cube_world_position;
    std::uint8_t element_red_level;
    std::uint8_t element_green_level;
    std::uint8_t element_blue_level;
    std::uint8_t element_black_level;
    CubeId element_cube_id = CubeId::Air;
    AxisDirection element_cube_direction;
};

struct TemporaryLightStore {
    std::uint8_t temporary_red_level;
    std::uint8_t temporary_green_level;
    std::uint8_t temporary_blue_level;
    std::uint8_t temporary_black_level;
    bool temporary_is_a_ray = false;
    bool temporary_is_surface = false;
};

struct NaturalLightQueueElement {
    Vector3I element_cube_world_position;
    AxisDirection source_world_face;
    std::uint8_t light_level;
    bool add_exposure = false;
};

struct NaturalDarkQueueElement {
    Vector3I element_cube_world_position;
    AxisDirection source_world_face;
    std::uint8_t dark_level;
    bool remove_exposure = false;
};

enum class SeasonInNorth {
    Spring,
    Summer, 
    Fall, 
    Winter,
};

enum class StructureId {
    Struct_DeadMediumConifer_Id,
    Struct_LushMediumEvergreen_Id,
    Struct_LushSoftDeciduous_Id,
    Struct_SpruceTree1_Id,
    Struct_SpruceTree2_Id,
    Struct_Cypress1_Id,
    Struct_Cypress2_Id,
    Struct_TundraShrub1_Id,

    Struct_TemperateShrub1_Id,

    Struct_Cactus1_Id,
    Struct_HardSticks_Id,

    Struct_PalmTree1_Id,
};

struct FloodFillElementFrontier {
    Vector3I element_world_position;
    int element_level;
};

struct FloodFillElement {
    Vector3I element_source_world_position;                         // the source position for the flood fill
    std::set<Vector3I> element_visited_world_position_setset;         // all visited cubes
    std::queue<FloodFillElementFrontier> element_frontier_queue;    // all cubes at the frontier
    int element_level_start;                                    // starting level, will deem element as grounded when at 0 for a solid cube
    int element_steps;                                          // max cubes to visit before deciding if floating or not
    bool element_is_grounded = false;
};

enum class CubeMotionState {
    Stationary,
    Moving,
    StructurallyDetached,
};

inline std::map<StructureId, std::vector<std::vector<std::vector<CubeId>>>> StructureId_To_StructureVector_Map = {
     // Map from Structure ID to the structure array itself.
     
    {StructureId::Struct_DeadMediumConifer_Id, Struct_DeadMediumConifer},
    {StructureId::Struct_LushMediumEvergreen_Id, Struct_LushMediumEvergreen},
    {StructureId::Struct_LushSoftDeciduous_Id, Struct_LushSoftDeciduous},
    {StructureId::Struct_SpruceTree1_Id, Struct_SpruceTree1},
    {StructureId::Struct_SpruceTree2_Id, Struct_SpruceTree2},
    {StructureId::Struct_Cypress1_Id, Struct_Cypress1},
    {StructureId::Struct_Cypress2_Id, Struct_Cypress2},
    {StructureId::Struct_TundraShrub1_Id, Struct_TundraShrub1},
};

struct ChunkStructurePositionData {
    std::array<StructureId, CHUNK_MAX_STRUCTURE_COUNT> structures_ids;
    std::array<Vector3I, CHUNK_MAX_STRUCTURE_COUNT> structures_chunk_positions;
    std::uint8_t structure_count = 0;  // The arrays in ChunkStructurePositionData may not be used to their full storage capacity---although they likely will, so this is here to ensure only the used storage is used.
};

// World State: These are variable configurations for a world.
struct WorldState {
 
    // Motion 
    Vector3D                world_level_position = {0.0, 0.0, 0.0};   // This is the world's position (relative to its world center) in the level.
    double                  world_rotation_radians = 0.0;         // This is the world's rotation angle in radians along its polar axis.
    double                  world_orbit_radians = 0.0;
    SeasonInNorth           current_world_season = SeasonInNorth::Summer;  // This is the current season in the northern hemisphere. It will be the opposite in the southern hemisphere.

    // Player
    Vector3I                default_spawn;
    float                   world_distance_to_player = 0.0f;
    bool                    remesh_lod_flag = false;  // flag for remeshing lod if needs clouds on the surface lod
    bool                    previous_remesh_lod_flag = false;

    // Render Distance
    std::optional<ChunkId>  current_anchor_chunk;   // This is the chunk that seeds a radius of active chunks around it, such as the player's current chunk.
    std::array<ChunkId, 3000>    active_chunks;          // These are all chunks within render distance.

    // Chunk Generation, Decoration, & Meshing
    std::map<ChunkId, ChunkAllCubeStates>       ChunkId_To_ChunkAllCubeStates_Map;    // Storage for ChunkAllCubeDataUnique (CubeId, natural and artificial light values, etc.).
    std::map<ChunkId, ChunkMeshes>                  ChunkId_To_Mesh_Map;                                        // ChunkId -> Mesh (vertices and indices). 
    std::map<ChunkId, ChunkStructurePositionData>   ChunkId_To_ChunkStructurePositionData_Map;
    // -
    std::deque<ChunkId>     active_chunks_pending_generation_deque;     // Queue of active chunks pending generation. Queue ensures no random search for an element.
    std::set<ChunkId>       active_chunks_pending_generation_set;       // Set of active chunks pending generation. Set ensures unique elements.
    std::deque<ChunkId>     active_chunks_pending_decoration_deque;     // Queue of active chunks pending decoration. Queue ensures no random search for an element.
    std::set<ChunkId>       active_chunks_pending_decoration_set;       // Set of active chunks pending decoration. Set ensures unique elements.
    std::deque<ChunkId>     active_chunks_pending_lighting_deque;    // Queue of active chunks pending decoration. Queue ensures no random search for an element.
    std::set<ChunkId>       active_chunks_pending_lighting_set;      // Set of active chunks pending decoration. Set ensures unique elements.
    std::deque<ChunkId>     active_chunks_pending_meshing_deque;        // Queue of active chunks pending meshing. Queue ensures no random search for an element.
    std::set<ChunkId>       active_chunks_pending_meshing_set;          // Set of active chunks pending meshing. Set ensures unique elements.
    std::set<ChunkId>       dirty_geometry_chunks;                      // Chunks that have just been updated regarding their geometry (cube placed/removed).
    std::set<ChunkId>       decorated_chunks_set;
    // - these are for improving performance:
    std::set<ChunkId>       edited_chunks_set;                          // set of chunks that have been edited by the player. only these chunks are saved when the player exits the world
    std::set<ChunkId>       chunk_needs_meshing; // replaces the old logic for iterative over entire chunk to check if it is all air or all solid. this is filled inside the chunk generation pipeline itself. this drastically speeds up performance!
    std::map<Vector2I, int>      ChunkUV_To_ChunkN_Map_xPos; // if a chunk generates all air, then all chunks above it must also be air, so this stores that uv location to prevent generating all air chunks. the n value is ther to avoid skipping over chunks BELOW the all air chunk
    std::map<Vector2I, int>      ChunkUV_To_ChunkN_Map_xNeg;
    std::map<Vector2I, int>      ChunkUV_To_ChunkN_Map_yPos;
    std::map<Vector2I, int>      ChunkUV_To_ChunkN_Map_yNeg;
    std::map<Vector2I, int>      ChunkUV_To_ChunkN_Map_zPos;
    std::map<Vector2I, int>      ChunkUV_To_ChunkN_Map_zNeg;

    
    // Lighting
    std::map<ChunkId, std::vector<Vector3I>> ChunkId_To_ExposedCubePositionsInChunk_Map;      // make a struct for 'std::vector<CubePositionInChunk>>'. --- ChunkId -> vector(CubePositionInChunk), which stores all cube positions that should recieve natural lighting. --- I'm pretty sure this shouldn't be combined with 'chunk_cube_data_MAP' since this store ONLY active chunks. Right, chunk_cube_data_MAP contains 'is_exposed' for each cube, and then that will be used anytime a chunk enters the active chunks to append a new chunk and surface cubes to this map. So, 'chunks_surface_cubes_nearby_MAP' does NOT have an equivalent for ALL chunks, since that would take way too long to iterate over to find a particular chunk. So, new elements in chunks_surface_cubes_nearby_MAP are calculated on the spot from 'is_exposed' for each cube in that chunk.
    std::map<Vector3I, TemporaryLightStore>  CubePositionInWorld_To_TemporaryArtificialLightStore_Map;
    std::set<ChunkId>                                   chunk_natural_lit;
    // - 
    std::array<AxisDirection, 3>                        current_illuminated_world_faces = {AxisDirection::zNeg, AxisDirection::xPos, AxisDirection::yPos};  // There are three illuminated faces at any given time {sunrising face, sunsetting face, polarface}. DO NOT MAKE ANY OF THESE 'NONE', otherwise account for this inside naturalLightingCall(). 
    std::array<AxisDirection, 3>                        previous_illuminated_world_faces = {AxisDirection::zNeg, AxisDirection::xPos, AxisDirection::yPos};
    std::uint8_t                                        current_face_illuminated_int = 5;  // initialized to invalid number
    std::uint8_t                                        previous_face_illuminated_int = 6;  // initialized to invalid number
    // -
    std::queue<LightQueueElement>                       pending_artificial_lighting;            // Cube world positions and additional necessary data that are pending artificial lighting.
    std::queue<DarkQueueElement>                        pending_artificial_darkening;           // Cube world positions and additional necessary data that are pending artificial darkening.
    // -
    std::queue<NaturalLightQueueElement>                pending_natural_lighting;               // Cube world positions and additional necessary data that are pending natural lighting.
    std::queue<NaturalDarkQueueElement>                 pending_natural_darkening;              // Cube world positions and additional necessary data that are pending natural darkening.
    // -
    std::map<Vector3I, std::uint8_t>                    processed_artificial_dark_levels;       // Cube world positions that have already been processed for artificial darkening.
    std::map<Vector3I, std::uint8_t>                    processed_natural_dark_levels;          // Cube world positions that have already been processed for natural darkening.
    bool                                                natural_darkening_active = false;       // NOT NEEDED
    std::set<ChunkId>                                   dirty_lighting_chunks;                  // Chunks that have just been updated regarding artificial and/or natural lighting.  
    // -
    std::uint8_t xPos_natural_light_level = 0;
    std::uint8_t xNeg_natural_light_level = 0;
    std::uint8_t yPos_natural_light_level = 0;
    std::uint8_t yNeg_natural_light_level = 0;
    std::uint8_t zPos_natural_light_level = 0;
    std::uint8_t zNeg_natural_light_level = 0;
    // - 
    int sunset_timer = 1;
    bool immediate_light = true;  // when the level starts, the light gets updated immediately once and never again.
    int time_since_sky_color_change_start = 0;
    Vector3F current_ground_color;

    // Physics
    std::set<Vector3I>                       active_cube_world_positions;
    std::map<Vector3I, CubeMotionState>      CubePositionInWorld_To_Moving_Map;      // not stored in CubeDataUnique because empty values by default is less storage than 0.
    std::map<Vector3I, std::uint8_t>         CubePositionInWorld_To_Cooldown_Map;    // not stored in CubeDataUnique because empty values by default is less storage than false.
    // -
    std::map<Vector3I, FloodFillElement>   CubePositionInWorld_To_FloodFillElement_Map;

    // PL-RGA
    std::map<int, std::vector<PlateRiverSegmentData>> PlateId_To_RiverCache_Map;  // a dictionary for each plate's vector of river segment data
    std::map<int, std::vector<PlateCraterData>> PlateId_To_CraterCache_Map;
    std::vector<Vector3F> plate_centers_list;
};
