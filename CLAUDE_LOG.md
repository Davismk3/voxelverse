
The purpose of this document is to log changes directly made by Claude Code, and changes recommended by Claude Code that Michael implemented himself (tagged "recommended"). 

Claude Code is utilized only to improve or correct implementations already done by Michael, and is not utilized to add new features or to edit more than ~20-30 lines of code per session. 

--

Instructions for Claude Code:

When to edit:
- Before beginning, provide an estimate for the number of lines of code that will be affected. Report this to Michael and ask for confirmation before proceeding.
- Only edit code when Michael explicitly asks you to implement something. Otherwise explain and give snippets so he can make the change himself.
- Keep edits to what was asked. Mention related problems you notice instead of fixing them unasked.
- Try to format all changes similarly to Michael's coding conventions, and try to minimize the number of changes.

Tagging every changed line:
- Add one of these comments to the end of each line you change:
    // Line added by Claude Code. (Entry N)
    // Line significantly edited by Claude Code. (Entry N)
    // Line slightly edited by Claude Code. (Entry N)
    // Line recommended by Claude Code, implemented by Michael. (Entry N)   <- Michael wrote it from Claude's suggestion
- "Significantly edited" = the line's behavior changed, including moving a line where the move is part of the fix. "Slightly edited" = wording, comments, or a small change that doesn't alter behavior much.
- Don't delete lines. Leave them in place, commented out, with a tag:
    /* old code here */  // Line removed by Claude Code. (Entry N)
- Brief explanations go after the tag in parentheses: // Line added by Claude Code. (Entry N) (reason)
- Match the surrounding code style (naming, spacing, comment style).
- Compile the changed files after editing (build-release has a Makefile target per .cpp) and report the result.

Adding an entry:
- Use the next entry number. Add it at the bottom of this file, below the previous entry, in this format:

    Entry N - Short Title

    Date: YYYY-MM-DD

    File: path/to/file.cpp (functions changed)

    TL;DR: One line explaining the core issue(s).

    Lines: X added, X significantly edited, X slightly edited, X removed.

    Changes:
    - One bullet per change, explaining what changed and why.

- Count tagged lines with grep (e.g. grep -c "added by Claude Code. (Entry N)") so the Lines counts match the code.
- If Michael later changes or deletes your tagged lines, don't restore them. Update counts only if he asks.

--

Entry 1 - Cube Flood Fill Bugs Resolved

Date: 2026-10-24

File: app/app_single/single_cube/cube_update.cpp (updateFloodFillCubes, addFloodFillCube)

TL;DR: Near unloaded chunks the flood fill read the wrong cubes, it marked air/fluid as part of the falling segment, and its depth-based limit could explore millions of cubes.

Lines: 14 added, 4 significantly edited, 4 slightly edited, 15 removed (12 debug std::cout, 3 from the old chunk checks).

Changes:
- Fixed the "neighbor not generated" check, which tested the frontier's chunk instead of the neighbor's.
- An unloaded neighbor chunk (or a frontier chunk that unloads mid-flood) now marks the flood as grounded. Before, the code fell back to the current chunk's data and read the wrong cube.
- Only Solid/Loose cubes are added to element_visited_set, so a floating segment no longer marks air/fluid cubes as Moving.
- addFloodFillCube now skips sources that aren't loaded Solid/Loose cubes, and adds the source to the visited set so it falls with its segment.
- Grounded is now decided by element_steps (solid cubes found) instead of BFS depth. flood_count (500 / 4000 for the player) now means "a segment larger than this many cubes is grounded".
- Removed all debug std::cout lines from the flood fill.

--

Entry 2 - Standable Climable Cubes

Date: 2026-10-24

Files: app/app_single/single_player/player.cpp (getImpassableCubeAABBs, aabbOverlapsImpassableCube, getPriorityCubeMoveThroughType, playerIsOnGround, playerCollisionSystem, Player::updatePositionInWorld), app/app_single/single_cube/cube_data.hpp

TL;DR: Climable cubes never counted as ground, so standing on top of sticks/vines/iron frame behaved like being inside them instead of standing on a solid block.

Lines: 4 added, 16 significantly edited, 0 slightly edited, 0 removed.

Changes:
- SoftWoodSticks, MediumWoodSticks, HardWoodSticks, Vines, and IronFrame now use the existing (previously unused) CubeMoveThroughType::climableAndStandable. Liquids stay climable.
- getImpassableCubeAABBs can treat a climableAndStandable cube as a solid obstacle, but only when the player's feet are at or above its top face (a one-way platform). This applies to both the collision system and the ground check.
- Holding crouch (shift) turns this off, so the player sinks into the cube and climbs as before.
- While inside a climableAndStandable cube, getPriorityCubeMoveThroughType returns climable, so climbing/sinking movement is unchanged.
- Side effect: while climbing inside a column, the cube below the player's feet acts as a floor unless crouch is held. Vines (sink_float_rate -1.0) used to slide the player down on their own; now the player stops on the vine below unless holding shift.

--

Entry 3 - Exposure Columns Passing Through Water

Date: 2026-10-24

File: app/app_single/single_world/world_light.cpp (Natural::updateNaturalLightQueue)

TL;DR: In-game exposure columns passed down through any translucent cube, including water, so a cube turning to Air at the ocean surface lit a full-brightness column to the sea floor. Generation never exposes water.

Lines: 2 added, 2 significantly edited, 0 slightly edited, 0 removed.

Changes:
- A new exposure column (add_exposure) no longer continues into Fluid cubes (water, lava, oil). Other translucent cubes like glass still pass it through.
- When the column stops at a fluid, the fluid directly below now gets regular fading light from the neighbor loop. Before, that neighbor was always skipped as "handled previously", so it would have received no light.
- Not changed: the darkening queue (remove_exposure) still descends through translucent/alpha cubes. It only removes light, so it doesn't cause this bug, but it does extra work in water.

--

Entry 4 - Fake Atmosphere For Distant World LODs (Recommended, Implemented By Michael)

Date: 2026-10-25

File: engine/engine_assets/basic.frag (main)

TL;DR: u_lod_tint added the sky color to the whole planet, so night sides glowed and colors washed out. It now copies the atmosphere shell's blend: mix toward the sky color by 0.5 * face sunlight.

Lines: 6 recommended (implemented by Michael).

Changes:
- color.rgb += u_lod_tint was replaced with color.rgb = mix(color.rgb, u_lod_tint, u_lod_tint_strength * max(ambient, face sunlight)), the same blend the translucent atmosphere pass produces.
- A new u_lod_tint_strength uniform (0 = off, 0.5 = matches the atmosphere's u_opacity) turns the effect on for distant worlds.

--

Entry 5 - Dynamic Sunlight From The Sun At The Level Origin

Date: 2026-10-25

File: app/app_single/single_world/world_light.cpp (updateNaturalLighting_Dynamic)

TL;DR: The lit faces came from world_orbit_radians + world_rotation_radians, a stand-in for the sun's direction. They now come from the actual direction to the sun at the level origin.

Lines: 0 added, 2 significantly edited, 0 slightly edited, 1 removed.

Changes:
- The sun's position (level origin) is converted into the world's local frame with levelPosition_To_WorldPosition, which applies both the world's level position and its rotation.
- local_sun_angle = atan2(z, x) of that position, in degrees. The existing quadrant table (which faces are lit, and which are rising/setting) and the season logic are unchanged; the table's lit faces already match atan2(z, x).
- Behavior change: for a world at orbit angle o, the real direction to the origin is o + 180 + rotation, while the old formula used o + rotation. Lit and dark sides are flipped compared with before, and now face the sun.
- Not changed: the sun_angle_radians parameter is still unused. The star world itself sits at the origin, so its angle comes out as 0; it's self-lit, so this is harmless.

--

Entry 6 - Smooth Fly Speed When Approaching A World

Date: 2026-10-25

Files: app/app_config.hpp, app/app_single/single_player/player_state.hpp, app/app_single/single_player/player.cpp (getFlySpeed), app/app_single/single_screen/screen_simulation.cpp (spaceUpdates, universeUpdates)

TL;DR: Fly speed changed in two sudden steps (space 14,400 -> 288 within 2,000 of an atmosphere -> 16 inside the world). It now shrinks smoothly with altitude above the nearest world's sea level.

Lines: 9 added, 0 significantly edited, 0 slightly edited, 6 removed.

Changes:
- New FLY_SPEED_ALTITUDE_RATE = 0.5 in app_config.hpp. getFlySpeed now returns clamp(altitude * FLY_SPEED_ALTITUDE_RATE, FLY_SPEED, FLY_SPEED * 900), still x3 in fast mode. Speed hits the space cap at ~29,000 altitude, is ~1,000 at 2,000, ~150 at the atmosphere top, and 16 near sea level.
- Speed proportional to altitude means you lose the same fraction of speed each second on approach, so the slowdown feels steady.
- New PlayerState::player_altitude, set each frame in universeUpdates to the smallest altitude over all worlds. Altitude = largest local axis distance (worlds are cubes, so this follows the faces rather than a sphere) minus mantle radius + ocean height.
- The same formula runs inside and outside the world, so there is no jump at the atmosphere boundary.
- Removed: the flight_modifier = 0.02 loop in spaceUpdates (flight_modifier is now always 1.0), and the in_world/space switch in getFlySpeed.
- Side effects: the star counts as a world, so the player also slows near it. Flying near the top of a world's atmosphere is faster than before (~150 instead of 16).

--

Entry 7 - Player Clipping Through The Ground

Date: 2026-10-25

Files: app/app_single/single_utility/aabb.hpp, app/app_single/single_utility/aabb.cpp, app/app_single/single_player/player.cpp (PlayerPosition::playerCollisionSystem)

TL;DR: The collision sweep ignores cubes the player's box already overlaps. Float rounding (landing) and the collision box flipping axis at world edges both left the box slightly inside a cube, so the player fell through.

Lines: 14 added, 12 significantly edited, 6 slightly edited, 0 removed.

Changes:
- AABB clip/move/expand/shrink/grow now take and return double instead of float. The gap to the floor was computed in double but rounded to float (~6e-8 error at size ~1), which is bigger than eps, so dy could land slightly inside the floor. The next frame the floor counted as "already overlapping" and was skipped.
- AABB::eps raised from 1e-8 to 1e-6, since level coordinates reach ~1e6 where double rounding is ~1e-10.
- playerCollisionSystem now pushes the player out of impassable cubes the box already overlaps, along the collision up axis, by the smallest amount that clears them (only if <= 1 block, to avoid teleporting). This covers the world-edge axis flip, and also chunks generating around the player, falling cubes landing on the player, and placing a cube inside the player.
- Not changed: climable/standable cubes are not pushed out of (only impassable ones).

--

Entry 8 - Push-Out Limit For World Edges

Date: 2026-10-25

File: app/app_single/single_player/player.cpp (PlayerPosition::playerCollisionSystem)

TL;DR: Entry 7's push-out only handled overlaps up to 1 block, but when the collision axis flips at a world edge, the box can suddenly overlap the ground by up to ~1.65 blocks. Those deeper overlaps were skipped, so the player still fell through at edges.

Lines: 0 added, 1 significantly edited, 0 slightly edited, 0 removed.

Changes:
- The push-out limit changed from 1.0 to PLAYER_TOTAL_HEIGHT (+ eps). After the flip the box extends ~1.65 below the eye along the new up axis (previously 0.2), so overlaps up to the player's height are expected.
- Cubes overlapping the player's head (e.g. a ceiling) need more than the player's height to clear, so they are still left alone instead of teleporting the player through them.

--

Entry 9 - Cubes Oscillating At World Edges

Date: 2026-10-25

File: app/app_single/single_cube/cube_update.cpp (new sidewaysMoveAllowed, CubePhysics::cubeFlow, cubeRoll, cubeTopple)

TL;DR: Edge cells have diagonal gravity, so all six face neighbors counted as "sideways", including ones pointing partly uphill. Cubes rolled/flowed/toppled up or across the edge, fell or rolled back, and repeated.

Lines: 10 added, 0 significantly edited, 0 slightly edited, 0 removed.

Changes:
- New sidewaysMoveAllowed(world, from, to, gravity): a sideways move is allowed only if it is partly downhill (dot(to - from, gravity) > 0), or level (dot == 0) and the destination has the same gravity direction.
- cubeFlow, cubeRoll, and cubeTopple skip any adjacent cube that fails this check.
- On flat faces nothing changes (gravity is one axis and the same everywhere, so level moves pass). At edges, cubes can only move down or around the edge, never back up it.
- Side effect: a cube on a face right next to an edge won't move sideways onto the edge cell itself; it can still move away from the edge or fall over it.
- Not changed (noticed): those loops read adjacent_cube_data_array[0..3] with % 4. The array holds 6 entries for diagonal gravity (only the first 4 are ever tried) and can hold fewer than 4 when neighbor chunks aren't loaded, which reads past the end of the vector.

--

Entry 10 - Mars-Like LOD Colors By Soil Type

Date: 2026-10-25

File: app/app_single/single_world/world_lod.cpp (new marsSoil_To_Color, getPixelColor)

TL;DR: LOD pixels were colored by climate only, so Mars-like worlds didn't show their gravel/dust/fine sand surface. Land pixels on Mars-like worlds are now colored by soil type.

Lines: 25 added, 0 significantly edited, 0 slightly edited, 0 removed.

Changes:
- New marsSoil_To_Color(soil, climate_color) uses the same soil -> surface cube mapping as applyMarsLike: PeatyDirt -> gravel (grey), LoamyDirt/SandyDirt -> dust (light grey), SiltyDirt -> fine sand (the usual desert orange). Other soils keep the climate color.
- getPixelColor applies it when world_geology is MarsLike and the pixel is land (above ocean height and not PolarIceCap). Sea and polar ice keep their existing colors, matching applyMarsLike placing water/ice there.
- Not matched: steep slopes (slope > 0.98) are bare rock in the chunks, but the LOD pixel doesn't sample slope, so those spots show their soil color.

--

Entry 11 - world_has_life Parameter For Structures

Date: 2026-10-25

Files: app/app_single/single_world/world_parameters.hpp (WorldParameters, Aerth preset), app/app_single/single_chunk/chunk_structures.cpp (decorateChunk)

TL;DR: Structures were placed on every world with Earth-like climates. They are now controlled by a new world_has_life parameter, which is true only for Aerth.

Lines: 2 added, 1 significantly edited, 0 slightly edited, 0 removed.

Changes:
- New WorldParameters::world_has_life (default false), set true in the Aerth preset (after has_ocean, to keep designated initializer order).
- decorateChunk now returns early when !world_has_life instead of when world_climates != EarthLike.
- Behavior change: Debug, Caelum, and Calcana (also Earth-like climates) no longer get structures.
- Not saved to world files: saved worlds take parameters from their preset before loading, so they pick up the preset value and old saves still load.

--

Entry 12 - Mars-Like Sky Colors For Caelum And Calcana

Date: 2026-10-25

File: app/app_single/single_world/world_parameters.hpp (Caelum and Calcana presets)

TL;DR: Caelum and Calcana had a dusty rose day sky {0.5, 0.3, 0.3}. They now use Mars-like oranges, slightly different from each other.

Lines: 0 added, 0 significantly edited, 2 slightly edited, 0 removed.

Changes:
- Caelum day_sky_color: {0.5, 0.3, 0.3} -> {0.76, 0.52, 0.32} (butterscotch orange).
- Calcana day_sky_color: {0.5, 0.3, 0.3} -> {0.82, 0.48, 0.26} (redder orange).
- day_sky_color also tints the atmosphere LOD shell and the fake atmosphere (u_lod_tint), so both worlds look more orange from space too.

--

Entry 13 - Continuous Block Placing And Breaking While Held (Finishing Michael's Start)

Date: 2026-10-25

Files: app/app_config.hpp, app/app_single/single_player/player_state.hpp, app/app_single/single_player/player.cpp (processInput, updateInteraction)

TL;DR: Place/break used "pressed" input (true for one frame), so holding the button did nothing extra. Now they use "down" input, and updateInteraction paces repeats while held.

Lines: 9 added, 2 significantly edited, 0 slightly edited, 0 removed. (Michael already passed m_time_elapsed into updateInteraction through worldUpdates; those lines are his and untagged.)

Changes:
- processInput: place_cube / pick_cube use inputMouseDown / inputKeyDown instead of the Pressed variants.
- updateInteraction: acts immediately on a new press, then waits CUBE_INTERACTION_INITIAL_DELAY (0.25 s), then repeats every CUBE_INTERACTION_REPEAT_DELAY (0.15 s, ~6-7 per second) while held. Releasing both buttons resets it so the next click acts immediately. Timing uses m_time_elapsed and a stored next-action time.
- New PlayerState fields: player_interaction_held, player_next_interaction_time. New constants in app_config.hpp.
- Unchanged: holding both buttons breaks (pick_cube is checked first). Holding Command also repeats placement.

--

Entry 14 - Gray Fallback LOD Color (Finishing Michael's Start)

Date: 2026-10-25

File: app/app_single/single_world/world_lod.cpp (worldFields_To_Color)

TL;DR: The default fallback LOD color was green. Michael set its primary to gray (128, 128, 128); the remaining three components were still green.

Lines: 0 added, 0 significantly edited, 3 slightly edited, 0 removed. (The primary line is Michael's and untagged.)

Changes:
- Fallback secondary/tertiary/four set to neutral grays {120,120,121}, {136,135,134}, {124,123,125}, the same grays used for Mars gravel.

--

Entry 15 - Europa-Like Geology

Date: 2026-10-25

File: app/app_single/single_chunk/chunk_cubes.cpp (new applyEuropaLike, applyChunkCubeDataUnique switch)

TL;DR: WorldGeologyPreset::EuropaLike existed (used by ArCaelum) but had no geology function, so it fell to the switch's default. It now generates a snowy, icy surface with a hidden ocean under an ice shell.

Lines: 22 added, 0 significantly edited, 0 slightly edited, 0 removed.

Changes:
- New applyEuropaLike. Surface: Snow where slope_sample <= 0.5, Ice where steeper (slope_sample = |du| + |dv|, so 1.0 is about 45 degrees).
- Below the surface: Ice within 8 blocks of the surface (ice shell, so the ocean is never exposed); SaltWaterFull from sea level down 30 blocks (hidden ocean); the column's rock_sample below that (seafloor); Ice anywhere else between the shell and sea level.
- No surface water or sea-level ice, unlike Earth/Mars-like.
- Tunables are named constants at the top of the function: ice_shell_thickness, ocean_depth, ice_slope.
- Added the EuropaLike case to the geology switch. Nothing outside chunk_cubes.cpp changed.

--

Entry 16 - Mars-Like LOD Sea-Level Pixels Still Green

Date: 2026-10-25

File: app/app_single/single_world/world_lod.cpp (getPixelColor)

TL;DR: worldFields_To_Color treats height < ocean as sea, but the Mars land check used height > ocean. Pixels exactly at sea level counted as land for the climate color (green on Earth-like climates) but were skipped by the Mars soil override.

Lines: 0 added, 1 significantly edited, 0 slightly edited, 0 removed.

Changes:
- is_land now uses >= so it matches the sea test. Every Mars-like pixel is now sea (blue), polar ice (white), or soil-colored. Michael had already mapped FineSand/Gravel and made marsSoil_To_Color's fallback gray, so no climate green remains.
- This line was added in Entry 10; it is now tagged as edited in Entry 16.

--

Entry 17 - LOD Passes Overlapping (Mixed Depth Scales)

Date: 2026-10-25

File: app/app_single/single_screen/screen_simulation.cpp (renderLODColorPass, renderLODDepthPass, renderLODAtmospherePass, SimulationScreen::render)

TL;DR: The LOD passes switched each world between getProjMatrix (0.1-1e6) and getProjMatrix_Large (20-2e6) with different distance cutoffs per pass, and the depth/atmosphere passes tested against chunk depth written with the other matrix. Depths from different matrices aren't comparable, so planets, atmospheres, and chunks overlapped incorrectly.

Lines: 4 added, 0 significantly edited, 0 slightly edited, 4 removed.

Changes:
- Every LOD, atmosphere, and ring now uses getProjMatrix_Large. Removed (commented) the per-world getProjMatrix switches: color pass !distance_flag, depth pass !distance_flag, atmosphere !distance_flag_2, and on-world rings.
- render() splits the depth buffer with glDepthRange: LOD passes write 0.5-1.0, chunk passes (opaque + translucent) write 0.0-0.5, reset to 0.0-1.0 before the overlay. Any chunk is always in front of other worlds, and LODs sort correctly against each other because they share one matrix.
- Trade-offs: each half keeps 23 bits of depth precision. Geometry closer than 20 units to the camera is clipped for LODs, which only matters inside another world's atmosphere (already skipped by on_world_flag).

--

Entry 18 - Item Overlay On Cube +Y Faces (Recommended, Implemented By Michael)

Date: 2026-10-27

Files: engine/engine_render/texture.hpp/.cpp (textureBind unit), engine/engine_assets/basic.vert, engine/engine_assets/basic.frag, app/app_single/single_cube/cube_primitive.cpp, app/app_single/single_screen/screen_simulation.cpp

TL;DR: Draw the first 12x12 tile of items_atlas.png on top of every cube's +Y face, using a second texture on texture unit 1.

Lines: 20 recommended (implemented by Michael), tagged in code with (Entry 18):
- texture.hpp/.cpp: textureBind(int i = 0) with glActiveTexture(GL_TEXTURE0 + i).
- basic.frag: second sampler u_texture_2 and toggle u_use_texture_2; `in vec2 v_item_uv;`; item_uv = v_item_uv / textureSize(u_texture_2, 0); overlay mixed by its alpha.
- basic.vert: `out vec2 v_item_uv;` and decoding the packed item corner bits into it (* 12.0 for pixels).
- cube_primitive.cpp (+Y face, lines 274-277): setItemIndex corners (0,14), (1,14), (1,15), (0,15).
- screen_simulation.cpp: shaderSetInt("u_texture", 0) / ("u_texture_2", 1) (lines 27-28); m_item_atlas.textureBind(1) + glActiveTexture(GL_TEXTURE0) after all menus are initialized (lines 1183-1184).
- The earlier textureBind(1) at line 1176 is now redundant (the later bind replaces it).

Michael doesn't fully understand these two yet. Short explanations to come back to:

1) setItemIndex v span (14 to 15):
- The 4-bit values are tile corners. The shader multiplies by 12 (pixels), then divides by 180 (atlas size) to get 0..1 UVs.
- stbi flips images when loading, so on the GPU v = 0 is the BOTTOM of the PNG.
- The atlas is 180 / 12 = 15 tiles tall (tiles 0..14 counted from the bottom). The PNG's top row is tile 14, which spans v corners 14 to 15 (pixels 168..180).
- The bottom-left tile (v 0 to 1) is fully transparent, which is why the overlay was invisible before.
- General rule: column c, row r counted from the top of the PNG -> u corners c..c+1, v corners 14-r..15-r.

2) textureBind(1) after the menus + glActiveTexture(GL_TEXTURE0):
- OpenGL keeps one "active texture unit". glBindTexture always binds to whatever unit is active.
- textureBind(1) makes unit 1 active and leaves it active.
- textureLoad calls glBindTexture without picking a unit, so any texture loaded afterwards lands on unit 1 and replaces the item atlas. The menus load font.png, which is why the overlay showed the font.
- So: bind the item atlas to unit 1 after every texture load, then switch the active unit back to 0 so later binds/loads use unit 0.
- Optional safety (not done): add glActiveTexture(GL_TEXTURE0) at the start of textureLoad so loads can never touch unit 1.

--

Entry 19 - Earlier Recommendations Implemented By Michael

Date: 2026-10-27

Files: app/app_single/single_level/level_initialize.cpp, app/app_single/single_world/world_lod.cpp, engine/engine_assets/basic.frag, app/app_single/single_screen/screen_simulation.cpp

TL;DR: Fixes I suggested earlier (seed, LOD lighting, sky matching, Mars soils) that Michael implemented himself. Tagged now so ownership tracking stays accurate.

Lines: 7 recommended (implemented by Michael), tagged in code with (Entry 19).

Changes:
- level_initialize.cpp: world.world_parameters.seed = simulation_seed + i. The seed typed in the create screen was never copied into the world parameters, so every world generated from seed 0.
- world_lod.cpp: the xNeg LOD face sets its static natural light on WorldFace::xNeg (was yNeg), so the opaque LOD's xNeg face lights from the correct sun intensity.
- world_lod.cpp: marsSoil_To_Color maps FineSand and Gravel (2 if lines; Michael chose the colors), so those soils no longer fall back to the climate's green.
- basic.frag: the match-to-sky visibility clamp has a 0.1 floor again, so unlit LOD faces stay faintly visible instead of matching the sky exactly.
- screen_simulation.cpp (atmosphere pass): the continue condition is (on_world_flag || distance_flag), which was a duplicated distance_flag typo; u_match_unlit_lod_to_sky is reset to false at the end of each world, so it no longer leaks into later worlds and the next frame.


--

Entry 20 - Item Overlay Leaking Into Inventory/Menus

Date: 2026-10-27

Files: engine/engine_assets/basic.frag, app/app_single/single_screen/screen_simulation.cpp (initializeCubeRendering)

TL;DR: Menus (inventory, HUD) also use basic.frag, where u_use_texture_2 defaulted to true and u_texture_2 read unit 0 (the block atlas). Every icon sampled one block-atlas texel and mixed it over itself, scrambling the cube textures.

Lines: 1 added, 0 significantly edited, 1 slightly edited, 0 removed.

Changes:
- basic.frag: u_use_texture_2 now defaults to false. This line was Michael's Entry 18 (recommended) line, now tagged as edited in Entry 20.
- initializeCubeRendering: m_cubes_shader sets u_use_texture_2 = true, so only the world shader draws the item overlay.
- Still safe for chunk side faces and LODs drawn with m_cubes_shader: their item bits are (0,0), which samples the item atlas's fully transparent bottom-left tile.

--

Entry 21 - Worlds Rotate About world_rotation_axis (Finishing Michael's Start)

Date: 2026-10-27

Files: app/app_single/single_player/player.cpp (playerCollisionSystem, Player::updateGravity_World), app/app_single/single_screen/screen_simulation.cpp (setSharedWorldShaderContext, renderLODAtmospherePass, renderTranslucentPass)

TL;DR: Michael added world_rotation_axis and switched conversions.hpp and the universeUpdates player carry-along to it. Six places still rotated worlds about y.

Lines: 0 added, 6 significantly edited, 0 slightly edited, 0 removed.

Changes:
- player.cpp: the three QuaternionD::axisAngleQuaternion({0,1,0}, world_rotation_radians) calls now use world.world_parameters.world_rotation_axis: collision world -> level conversion, the Entry 7 push-out (retagged from Entry 7 to Entry 21), and updateGravity_World's gravity -> level conversion (player_up).
- screen_simulation.cpp: the three per-world a_normal uniforms (the vertex shader's rotation axis) now use world_rotation_axis: chunks/LODs (setSharedWorldShaderContext), atmospheres/rings, translucent chunks.
- Left on y: the "world orbits y axis" a_normal lines in the LOD passes (overwritten right after by setSharedWorldShaderContext), the skybox sun axis, and updateGravity_Space (rotates by 0).
- The axis must be unit length (the preset uses .vectorNormalized()).
- Not done (optional): updateNaturalLighting_Dynamic still picks the lit polar face by season instead of from the sun direction's y component, so a tilted world's poles light by the season rule.

--

Entry 22 - Spin About Local Y, Tilted By world_rotation_axis

Date: 2026-10-27

Files: app/app_single/single_utility/conversions.hpp (new worldTiltAxisAngle, worldOrientation; the 4 conversions), app/app_single/single_player/player.cpp, app/app_single/single_screen/screen_simulation.cpp (setSharedWorldShaderContext and the 3 a_normal lines), engine/engine_assets/basic.vert

TL;DR: Entry 21 rotated worlds by Rot(world_rotation_axis, angle), which spins the local frame around a level axis, so a tilted world's local y swept around the axis in a cone (a wobble). Worlds now spin about their own local y, and a fixed tilt points that y along world_rotation_axis.

Lines: 18 added, 11 significantly edited, 0 slightly edited, 0 removed. (The 6 Entry 21 lines were changed again and are now tagged Entry 22.)

Changes:
- New worldTiltAxisAngle(world): the shortest rotation from local y (0,1,0) onto world_rotation_axis (axis = cross(y, a), angle = atan2(|cross|, dot)). If the axis is parallel to y, it uses (1,0,0) with angle 0 or pi.
- New worldOrientation(world) = Rot(axis, angle) * Tilt, which equals Tilt * Ry(angle): spin about local y, then tilt.
- The 4 conversions in conversions.hpp and the 3 quaternions in player.cpp (collision, push-out, gravity) use worldOrientation.
- basic.vert: new a_tilt_axis / a_tilt_angle uniforms (default: no tilt); the spin about a_normal is followed by the tilt.
- setSharedWorldShaderContext sets the tilt uniforms per world. The 3 a_normal lines from Entry 21 are back to local y (0,1,0).
- Unchanged and still correct: the player carry-along in universeUpdates (Rot(axis, delta) per frame), since Rot(a, angle + delta) * Tilt = Rot(a, delta) * Rot(a, angle) * Tilt.
- Menus, HUD, and skybox keep the default (no tilt).

--

Entry 23 - Missing Explicit Template Instances In utility_queries.cpp

Date: 2026-11-09

File: app/app_single/single_utility/utility_queries.cpp (explicit template instances at the bottom; cubePositionInWorld_From_PositionInWorld, p_cubeDataUnique_From_PositionInWorld, worldFace_From_PositionInWorld, mantleProjectedPositionInWorld_From_PositionInWorld)

TL;DR: The template query bodies live in utility_queries.cpp, so other .cpp files only see declarations and need explicit instances to link against. Most were missing (Undefined symbols at link), and four bodies didn't compile once instantiated because vectorStaticCast was called without its target type.

Lines: 12 added, 0 significantly edited, 4 slightly edited, 0 removed. (Plus 6 lines tagged recommended: Michael's first instances.)

Changes:
- Added the 12 remaining explicit instances named in the linker errors: cubePositionInWorld<double>, p_cubeDataUnique<int>, worldFace<int/double>, gravityDirection<int/double>, mantleProjectedPosition<int/double>, polarPosition<int/double>, positionInWorld_From_SurfacePositionInWorld<int>. Also cubeId_From_PositionInWorld<int>, which other files may call and which was only implicitly instantiated by rayCastCube.
- Michael's 6 existing instances (worldPositionIsInWorld, chunkId_From_PositionInWorld, levelPosition/worldPosition) are tagged recommended.
- vectorStaticCast(world_position) -> vectorStaticCast<int>(world_position) in 4 bodies. vectorStaticCast<U, T> can't deduce U, so these never compiled for any T; it only went unnoticed because nothing instantiated them in this file.
- Full build links cleanly.
- Not done: AllWorldFaces_From_PositionInWorld (line 148) has the same vectorStaticCast bug, and cubeId_From_PositionInWorld<double> calls cubePositionInChunk_From_CubePositionInWorld(Vector3I) with a Vector3<double>. Neither is instantiated today; both will fail to compile if an instance is added.
- Calling any query template with a new type (e.g. float) needs a new instance line here, or it fails at link time.

--

Entry 24 - Sky Object Opacity Applies To Stars And Night

Date: 2026-11-16

File: app/app_single/single_level/level_render.cpp (Render::renderSkybox, Render::renderWorlds_Color)

TL;DR: The sky mesh was drawn twice, and the second draw ignored every opacity value, so stars never faded. At night, planets faded toward a stale day sky color because u_current_sky_color was only set for daytime moons.

Lines: 4 added, 2 significantly edited, 0 slightly edited, 5 removed.

Changes:
- renderSkybox: object_opacity_in_sky_day / _night now multiply star_opacity. Before, they were written to u_opacity and immediately overwritten by u_opacity = star_opacity.
- renderSkybox: one sky draw instead of two. The additive glBlendFunc pair now wraps the existing star_opacity draw. The second draw (always at u_opacity 1.0) is commented out.
- renderWorlds_Color: u_fade_to_sky is set only for sky objects (inside the "not the player's world" check). Before, it was set for every world, including the one the player stands on.
- renderWorlds_Color: u_current_sky_color is set for every sky object, day or night, so at night objects fade toward night_sky_color. The old day-only line is commented out.
- Compiled level_render.cpp: no errors (only existing warnings in world_parameters.hpp).
- Not done: the two duplicate u_opacity = 1.0 resets after the sky draw (harmless). The opacity values are read from the observer's world (p_current_world), as Michael changed them before this entry.

--

Entry 25 - Natural Light Across Chunk Borders

Date: 2026-11-17

Files: app/app_single/single_chunk/chunk_lighting.cpp (lightChunk), app/app_single/single_world/world_lighting.cpp (NaturalLocal::updateNaturalLightQueue, NaturalLocal::updateNaturalDarkQueue)

TL;DR: Natural light didn't blend across chunk borders. Light from an older chunk never flowed into a newly generated one, and the natural queues wrote light to the opposite side of a chunk when the neighbor chunk wasn't loaded. lightChunk also dereferenced a null neighbor.

Lines: 9 added, 5 significantly edited, 1 slightly edited, 2 removed.

Changes:
- lightChunk: a null neighbor (chunk not generated) now continues. Before, it was dereferenced into a reference and read by getExposure before the null flag was checked (undefined behavior).
- lightChunk: removed the neighbor_chunk_not_generated seeding. It queued border cubes toward the missing chunk, which (with the bug below) wrote light into the wrong cubes.
- lightChunk: new "Existing Neighbor Light Flows Into This New Chunk" block. A border neighbor in an already-generated chunk with natural light above MINIMUM_LIGHT_LEVEL + 1 is pushed with its stored level (add_exposure false), so flood-filled light (caves, shadow edges) continues into the new chunk instead of leaving a seam.
- world_lighting.cpp: the below-cube and neighbor checks in both natural queues now also require HelperFunctions::cubeChunkLoaded, matching the artificial queues. pullDataForNatural falls back to the current chunk when the neighbor chunk is missing, and the wrapped chunk position pointed at the opposite face of the current chunk.
- Compiled chunk_lighting.cpp and world_lighting.cpp: no errors, no new warnings.
- Not done: pullDataForNatural / pullDataForArtificial still silently fall back to the current chunk; every caller must check cubeChunkLoaded first. Open-air border faces now push up to a full face of exposed neighbors per new chunk (they're skipped quickly when they don't improve anything), so watch chunk generation time.

--

Entry 26 - Smooth Lighting Per-Vertex Occlusion

Date: 2026-11-18

File: app/app_single/single_chunk/chunk_mesh.cpp (smoothLighting)

TL;DR: Michael attempted smooth lighting (darkening face edges and corners where blocks meet) himself and was close, but his darken/relight passes gave wrong corners: the relight pass undid darkening from the perpendicular side, because each vertex is shared by two sides. Claude Code's per-vertex side/side/corner method is more efficient and intuitive, and Michael implemented it.

Lines: 2 added, 0 significantly edited, 0 slightly edited, 0 removed. 17 recommended by Claude Code, implemented by Michael.

Changes:
- Michael's approach (kept in the file, commented out): one pass darkened both vertices of every edge with a solid block beside the neighbor (air) cell, then a second pass relit both vertices of every edge with an open side (and an open cube beside the original cube). A vertex darkened by a wall on one side was relit by a ledge on its other side, so corners where a wall meets a drop-off came out bright.
- Recommended, implemented by Michael: each vertex is now computed once from its own three neighbors in the air layer: its two sides (vertex_sides, built from Michael's vertex_indices tables) and the diagonal corner block. occlusion = (side1 && side2) ? 3 : side1 + side2 + corner, which gives 0 (open) to 3 (inside corner), and shadows fade out naturally at ledges. Each vertex is written exactly once, so side order no longer matters, and the relight pass isn't needed.
- Michael's tweak: the darkening per occlusion level uses the existing 'level' parameter (vertex_level = original_level - occlusion * level, clamped to MINIMUM_LIGHT_LEVEL).
- Added by Claude Code: a comment above the new block crediting Michael's attempt, and a comment labeling his original code below it.
- Compiled chunk_mesh.cpp: no errors.
- Not done: original_level still comes from the raw getNaturalLight instead of the side-attenuated value, so unoccluded vertices on side faces can be brighter than the face's base light. The ignore_0..3 variables in smoothLighting are now unused.

--

Entry 28 - Smiley Face Star Constellation

Date: 2026-11-20

File: app/app_single/single_level/level_render.cpp (initializeSkyBox)

TL;DR: Michael asked for the empty "if (1 < 10)" block in initializeSkyBox to place 10 stars as a smiley face constellation: two eyes and an eight-star smile. (Numbered 28 because Entry 27 is the voxelverse_experimental performance pass.)

Lines: 13 added, 0 significantly edited, 2 slightly edited, 0 removed.

Changes:
- The condition is now "i < 10" instead of "1 < 10". "1 < 10" is always true, so it would have moved all 210 stars into the face.
- Stars 0 and 1 are the eyes, at 0.06 radians left/right of and 0.06 radians above the constellation center. Stars 2-9 are the smile, spread evenly along the bottom of a circle of radius 0.12 radians (207 to 333 degrees).
- The center is the +x direction of the skybox, with +y as the face's up and +z as its right. Each offset direction is normalized and scaled to the same radius (5000) as the other stars.
- Constellation stars use a fixed size of 25 so the face reads evenly.
- The galaxy roll now requires i >= 10, so a constellation star can't turn into a galaxy. randomFloat is still called for every star, so the other 200 stars keep the same random sequence as before.
- Compiled level_render.cpp: no errors, no warnings.
- Not done: the constellation's direction and orientation are fixed in skybox (level) space, so how it looks from a planet depends on where the player is standing and which way they face.

--

Entry 29 - Slope Vertex Logic

Date: 2026-11-21

File: app/app_single/single_cube/cube_primitive.cpp (slopeFacePrimitives)

TL;DR: Michael asked for the vertex logic in slopeFacePrimitives' if (is_upside_down) {} else {} block to be finished. Instead of writing out each direction/face case (about 300 lines), one ~30-line builder covers all four horizontal slope directions, both upright and upside-down. Michael chose this approach.

Lines: 30 added, 0 significantly edited, 0 slightly edited, 1 removed (an 18-line block, tagged once).

Changes:
- New lambda buildSlopeFace(from_y, to_y). It builds the face's full-cube corners in the same winding order cubeFacePrimitives uses (from a {x sign, y sign, z sign, uv index} table indexed by cube_face). Corners on the cube_direction side that sit at from_y are moved to to_y.
- Results: on the top/bottom face, the moved corners form the sloped face (a quad). On a side face, the moved corner lands on an existing corner, so it's dropped and the face becomes a triangle. The face on the slope side loses two corners and returns an empty Primitive. The back face is unchanged. Keeping each face's original corner order preserves the winding, so face culling still works.
- Upright (is_upside_down false, slope points y positive): buildSlopeFace(yPos, yNeg), so the top corners on the slope side drop. Upside-down (slope points y negative): buildSlopeFace(yNeg, yPos), so the bottom corners on the slope side rise.
- y is always "up", as Michael specified (block orientation is handled elsewhere). Slope directions yPos/yNeg aren't handled by the builder and fall through to the existing switch below the block, which is unchanged.
- Michael's partial xPos case in the else branch is commented out. buildSlopeFace covers it. It also returned without using its quad, and fell through into default.
- Compiled cube_primitive.cpp: no errors from this change. An existing -Wreturn-type warning is at line 74 (getCubeFaceTexture: the switch's default has no return), not part of this entry.
- Not done: slope faces don't get overlay or item UVs, which matches the existing slope code. Triangles skip smooth lighting because of Michael's vertices.size() == 4 guard in chunk_mesh.cpp. Untested in game.

Entry 30 - Smooth Lighting Sample Cell For Sloped Faces

Date: 2026-11-24

File: app/app_single/single_chunk/4_chunk_mesh.cpp (smoothLighting)

TL;DR: Sloped faces sampled occlusion around the single cube_face neighbor (e.g. the cell above the slope). The low edge of a slope sits a full block below that layer, so whether its vertices darkened depended on whatever happened to be one layer up, which looked like a per-axis-direction bug. Sloped-face vertices now sample the cell they actually touch.

Lines: 16 added, 0 significantly edited, 3 slightly edited, 0 removed.

Changes:
- Sloped faces are detected inside smoothLighting from the face's own normal: the cross product of the first two edges (counter-clockwise winding, outward). A normal with two non-zero axes is a sloped face. No signature or call-site changes; square faces and triangles are unaffected.
- Per vertex, for sloped faces only, the sample cell is the vertex nudged 0.35 outward along each non-zero normal axis and rounded. The axis along the slope edge stays at the cube's own coordinate (rounding the exact 0.5 there would flip between cells depending on the sign of the coordinate). Example for a yNeg_xNeg slope: bottom-edge vertex (x+0.5, y-0.5) -> cell (x+1, y), the cell in front of the low edge; top-edge vertex (x-0.5, y+0.5) -> cell (x, y+1), the cell above, the same as before.
- side1, side2 and corner now offset from that sample cell instead of neighbor_cube_world_position (3 lines, slightly edited). The side axes are unchanged (still from cube_face).
- If the sample cell itself is solid (a sloped-face vertex sitting in a crevice), occlusion is set to 3.
- Compiled 4_chunk_mesh.cpp: no errors or warnings from this change.
- Not done: untested in game. original_level is still the light of the cube_face neighbor for every vertex, not the sample cell's own light. The chunk-border branch of meshChunk still has no slope-neighbor handling (noted to Michael, not changed).

Entry 31 - Walkable Slopes (Stair Collision And Step-Up)

Date: 2026-11-24

File: app/app_single/single_player/player_position.cpp (getImpassableCubeAABBs, playerCollisionSystem)

TL;DR: Sloped cubes collided as full 1x1x1 boxes, so the player hit them like walls. Michael chose the cheaper of two approaches: each slope now collides as 4 stacked boxes (0.25 steps), and the player automatically steps up ledges of 0.3 or less while grounded.

Lines: 43 added, 0 significantly edited, 0 slightly edited, 0 removed.

Changes:
- getImpassableCubeAABBs: for an impassable cube with the slope bit set, emit 4 slabs instead of one box. The slabs come from the slope's two full faces (getAxisDirections_From_SlopeOrientation): measured toward the second full face, slab k spans v in [-0.5 + 0.25k, -0.25 + 0.25k], and toward the first full face it spans u in [-v1, 0.5]. Each step's top therefore sits on or slightly above the visible slope surface, so the player never sinks into it. This works for all 12 orientations and on every planet face; whether a slope is walkable falls out of the step-up along collision_up.
- playerCollisionSystem: after the normal sweep, if the player is grounded and the sideways part of the move was cut short, the move is retried from the starting box: up by step_height (0.3) along collision_up, then the sideways move, then back down by however far it went up. The retry is kept only if it gets further sideways than the normal sweep. Obstacles for the retry come from the search box extended upward by step_height.
- When a step-up is used, the vertical part of player_velocity is removed. Velocity is derived from the position change, so without this the 0.25 lift would read as a large upward speed and launch the player.
- step_height 0.3 is above the 0.25 slope steps and below the 0.5 half blocks, so half blocks and full blocks still need a jump.
- Compiled player_position.cpp: no errors or warnings from this change.
- Not done: untested in game. Walking up has a small bump at each 0.25 step, and walking down drops 0.25 per step under gravity. The camera is not smoothed during a step-up. Upside-down and vertical slopes also collide as stairs, which roughly fits their shape but they can't be walked up.

Entry 32 - Save File Header For World Seeds And Level Preset

Date: 2026-11-24

Files: app/app_single/single_level/level_save.cpp (writeData/readData for World and Level, new loadLevelHeader), level_save.hpp (declaration), level_start.cpp (startLevel)

TL;DR: Loaded levels showed chunk borders. Michael saved each world's seed, but it was read at the end of startLevel, after startWorld had already cached seed-dependent data (plate centers, LOD image, world meshes) using seed 0 + i. Regenerated chunks mixed the two seeds and didn't line up with the saved edited chunks. The seeds and the level preset now go in a header at the start of the save file and are read before any world is built.

Lines: 25 added, 2 significantly edited, 0 slightly edited, 3 removed.

Changes:
- level_save.cpp: the save file now starts with a header: level_preset, the world count (uint64), then each world's seed. The per-world seed write/read in writeData/readData(World) is commented out. The preset write/read in the Level functions moved into the header (2 lines, significantly edited).
- readData(Level) reads past the header and throws if the saved world count doesn't match the level's, instead of silently reading out of sync.
- New loadLevelHeader(level_name, level_preset, world_seeds): opens the save and reads only the header. Declared in level_save.hpp.
- startLevel: when loading, calls loadLevelHeader first, which sets g_screen_data.level_preset before world_presets is chosen and fills saved_world_seeds. Each world's seed is the saved seed when one exists, otherwise simulation_seed + i (the old line is commented out). Also copies g_screen_data.level_preset into r_level.level_parameters.level_preset; it was never set, so every save wrote the default preset.
- Compiled level_save.cpp and level_start.cpp: no errors from this change. The existing -Wreturn-type warning at level_start.cpp:7 (empty iterateSpawn) is not part of this entry.
- Not done: the file format changed, so existing saves (New Level.dat) must be deleted. Orbit angles in startLevel still use simulation_seed (0 on load), but loadLevel overwrites them with the saved values. Untested in game.

Entry 33 - HUD Slot Panels, Inventory Next Button, Geometry Toggle And Half Placement

Date: 2026-11-24

Files: app/app_single/single_level/level_ui.cpp (initializeHudMenu_Creative, initializeInventoryMenu_Creative, hotbarInputProcess, menusInputProcess), app/app_single/single_player/player_interact.cpp (placeCube, PlayerUpdateInteraction), app/app_single/single_player/player_state.hpp (PlayerState)

TL;DR: The creative hotbar slots were plain gray quads, the inventory tab could only be switched with the N key, and the Geometry button did nothing. The hotbar slots are now panels, the inventory has a Next button, and the Geometry button switches placement between full cubes and half geometry (slopes for solids, half versions for liquids).

Lines: 47 added, 5 significantly edited, 0 slightly edited, 16 removed.

Changes:
- initializeHudMenu_Creative: the 10 hotbar background quads (addBasicQuad) are replaced by 10 Panels, configured like the survival HUD's block_slot_panel, at the same 0.1 step as the cube icons. Panels draw before texture quads in Menu, so the icons stay on top.
- hotbarInputProcess (fix after a crash in game): it highlighted the selected slot by re-tinting hud_menu.m_basic_quads[0..9], which now only holds the crosshair, so it read out of bounds in setPrimitive_VoxelverseTint. It now sets m_panels[i].m_panel_config.tint instead: UI_BRIGHTNESS for every slot, 1.0 for the selected one (2 lines significantly edited, 2 old lines commented out). Panel tint is a draw-time uniform, so no mesh rebuild is needed. Panels are stored in m_panels, so hud_menu.m_texture_quads[hotbar_index] in the hotbar update still points at the right icon. The crosshair is still a basic quad.
- initializeInventoryMenu_Creative: added a Next TexturedButton and text at (0, -0.85), copying the Geometry button's config. It is a TexturedButton (m_texture_buttons[1]) rather than a Button, because the hover/release loop maps m_buttons[i] to inventory[i]. Its text is m_texts[3].
- menusInputProcess: the tab switch now runs on the N key or a Next button release (1 line, significantly edited). After the rebuild, the Geometry label is set back to "Geometry: Half" if half placement is on, since the rebuild always writes "Geometry: Cube".
- menusInputProcess: a Geometry button release (m_texture_buttons[0]) flips player_place_half, updates m_texts[2] and marks the mesh dirty.
- player_state.hpp: new bool player_place_half = false. It lives on the player so placement can read it; it is not saved.
- placeCube takes place_half (signature and call, 2 lines significantly edited). When it is on:
  - Liquids with a half_version_id other than Air are placed as their half version. The direction is still set from the world face.
  - Solid cubes (CubeGroup::Solid, except spotlights) are placed as a slope. Its full faces are below (opposite the world face) and the far side (the player's look direction with the world-face axis removed, rounded to the strongest axis). This is the same (below, neighbor) convention as terrain slopes in 1_chunk_generate.cpp, so the slope rises away from the player like a stair.
  - Gas and loose cubes are placed as full cubes.
- Compiled level_ui.cpp and player_interact.cpp: no errors or warnings from this change. The existing -Winitializer-overrides warnings in world_parameters.hpp are not part of this entry.
- Not done: untested in game. The Next button is at the bottom of the screen and may overlap the inventory background; its position may need adjusting. Loose cubes (sand, gravel) cannot be placed as slopes. The tab rebuild still clears and rebuilds the whole inventory menu.

Entry 34 - Half Liquid Fill And Flow Fixes

Date: 2026-11-24

File: app/app_single/single_cube/cube_physics/physics_basic.cpp (cubeFill, cubeFlow)

TL;DR: Two old bugs in liquid physics. cubeFill set air_cube_state twice instead of setting full_cube_state, so two merging halves produced a full cube on top and Air below. cubeFlow turned a full cube into a single half and left the neighbor unchanged, so half the liquid disappeared on every flow.

Lines: 1 added, 2 significantly edited, 1 slightly edited, 3 removed.

Changes:
- cubeFill: full_cube_state.cube_id is now set to full_version_id (it was writing to air_cube_state, so full_cube_state kept the default CubeId::Air). replaceCubes puts the source state at the upper half and the destination state at the lower half, so the upper position now becomes Air and the lower one becomes the full liquid, instead of the reverse. Both states also get the half cube's direction, like the other physics cases (1 line added to read it, 1 line slightly edited).
- cubeFlow: first_cube_state is now half_version_id instead of adjacent_cube_id. swapCubes writes the first state to the neighbor and the second to the cube's own position, so a full cube now splits into two halves (its own position and the neighbor) as the function's comment describes, instead of shrinking to one half.
- Compiled physics_basic.cpp: no errors or warnings from this change. The existing -Winitializer-overrides warnings in world_parameters.hpp are not part of this entry.
- Not done: untested in game. Because flowing no longer loses liquid, puddles will spread wider than before. Half liquids on flat ground still don't spread sideways (the Cube Wave case is commented out), and only move by falling or toppling.

Entry 35 - Inventory Header Layout And HUD Slot Spacing

Date: 2026-11-24

File: app/app_single/single_level/level_ui.cpp (initializeInventoryMenu_Creative, initializeHudMenu_Creative)

TL;DR: The inventory's Geometry and Next buttons sat far above and below the inventory panel, the panel was a fixed height with mostly empty space, and the HUD slot panels overlapped. The buttons now sit in a header strip at the top of the panel, the panel fits its rows, and the HUD slots are sized to leave a gap.

Lines: 9 added, 10 significantly edited, 1 slightly edited, 11 removed.

Changes:
- Background panel: the height now comes from the number of rows ((count + 19) / 20). The top is one step above column_start, which leaves a header strip for the buttons; the bottom is one step below the last row. It was a fixed ±0.5, but the tabs only have 3-4 rows.
- Geometry button: moved from (0, 0.85) into the header strip, left-aligned with the first column. Changed from Large (120x12 texture) to Small (58x12), sized 0.04 tall with width 0.04 * 58 / 12 so the texture isn't stretched. Text size 0.0375 -> 0.03 so "Geometry: Cube" fits.
- Next button: moved from (0, -0.85) into the header strip, mirrored to the right. Its text is now "Next Tab".
- New "Tab 1 / 2" text, centered between the two buttons (m_texts[4]). It updates on a tab change because the tab switch rebuilds the menu.
- HUD slots: the panel border adds width * height * pixel_size / 12 on each side (0.031 at the old 0.05 size), so each slot reached 0.081 from its center while the slots are 0.1 apart. The center is now half_size * 0.67 (0.0335), so a slot reaches 0.0475 and leaves a 0.005 gap. The cube icons (0.04) sit over the center and part of the border, which matches the inventory slots.
- Compiled level_ui.cpp: no errors or warnings from this change. The existing -Winitializer-overrides warnings in world_parameters.hpp are not part of this entry.
- Not done: untested in game. The panel and button sizes are worked out from the code, not checked on screen, so the header spacing and text fit may need adjusting.

Entry 36 - Half Placement For Loose Cubes And Half Inventory Icons

Date: 2026-11-24

Files: app/app_single/single_player/player_interact.cpp (placeCube), app/app_single/single_level/level_ui.cpp (initializeInventoryMenu_Creative, menusInputProcess, initializeLevelUI)

TL;DR: Half placement (Entry 33) only sloped CubeGroup::Solid cubes, but every soil, sand, gravel and snow cube is CubeGroup::Loose, so those were still placed as full cubes. The inventory icons also didn't change with the Geometry button. Loose cubes now slope too, and in half mode the icons show triangles for slope-able cubes and bottom halves for liquids.

Lines: 17 added, 7 significantly edited, 0 slightly edited, 14 removed.

Changes:
- placeCube: the slope branch now accepts CubeGroup::Solid or CubeGroup::Loose (spotlights still excluded). The toggle itself worked: the inventory menu processes its textured buttons, and the release check is the same one the pause menu uses.
- initializeInventoryMenu_Creative takes a new place_half parameter (both calls pass player_place_half). The Geometry label comes from it.
- Inventory icons: with place_half on, a cube that placeCube would slope is drawn as a right triangle (right angle at the bottom right, counter-clockwise like the quad's first triangle, so it isn't culled). A liquid with a half version is drawn as the bottom half of its icon with the bottom half of its texture. The tint and light setters run on whichever primitive was chosen. The menu sizes each draw by the primitive's own index count, so a 3-index triangle is fine.
- menusInputProcess: Next/N and the Geometry button now share the same rebuild. Next switches the tab and Geometry flips player_place_half, then the menu is cleared and rebuilt with the current place_half, so the icons and label always match. This replaces the Entry 33 label patch after the tab rebuild and the separate Geometry else-if (7 Entry 33 lines commented out with Entry 36 removed tags; Entry 33's counts are left as they were).
- Compiled level_ui.cpp and player_interact.cpp: no errors or warnings from this change. The existing -Winitializer-overrides warnings in world_parameters.hpp are not part of this entry.
- Not done: untested in game. The HUD hotbar icons still show full squares in half mode. The "which cubes can be half" rule is now written in both placeCube and the inventory loop; a shared helper would keep them in sync. Loose cubes are affected by physics: a sloped soil cube that falls or topples is moved by swapCubes with a fresh state, so it lands as a full cube. Light bulbs are Solid, so they can be placed as slopes.

Entry 37 - Half Liquids Combine When Falling, And Half Geometry HUD Icons

Date: 2026-11-24

Files: app/app_single/single_cube/cube_physics/physics_basic.cpp (updateCubePhysics), app/app_single/single_cube/cube_parameters.hpp (new cubeCanBeSloped), app/app_single/single_player/player_interact.cpp (placeCube), app/app_single/single_level/level_ui.cpp (new setHalfIcon and hotbarIconPrimitive, initializeInventoryMenu_Creative, initializeHudMenu_Creative, menusInputProcess)

TL;DR: A liquid's CubeId_To_CubeFallsIn_Map includes its own half version, so when a half liquid landed on another half, cubeFall swapped the two halves and returned before cubeFill could combine them. Fill is now checked before falling. The creative HUD's hotbar icons now also show half geometry (triangles for slope-able cubes, bottom halves for liquids).

Lines: 53 added, 2 significantly edited, 1 slightly edited, 60 removed.

Changes:
- updateCubePhysics: new Case 1 runs cubeFill first for half liquids; the old Case 3A fill (after the fall) is commented out. Everything else keeps its order. A half falling onto air still falls, because cubeFill only acts when the cube below has the same id. Together with the Entry 34 fixes, two halves now become one full cube in the lower position.
- cube_parameters.hpp: new inline cubeCanBeSloped(cube_parameters): Solid or Loose, not a spotlight. placeCube uses it (1 line slightly edited; its Entry 33 is_spotlight line is commented out). The icons use it too, so placement and icons can't disagree.
- level_ui.cpp, new anonymous-namespace helpers:
  - setHalfIcon(icon, cube_parameters, place_half): turns a cube icon quad (top left, bottom left, bottom right, top right) into a triangle with the right angle at the bottom right, or moves its two top corners halfway down, UVs included, for liquids with a half version.
  - hotbarIconPrimitive(cube_id, i, place_half): builds the icon for hotbar slot i (center -0.5 + 0.1i, -0.8, half size 0.04), applies setHalfIcon, then the tint when the cube has no overlay.
- initializeInventoryMenu_Creative: the Entry 36 icon block (14 lines) is commented out and replaced by one setHalfIcon call.
- initializeHudMenu_Creative and the hotbar update in menusInputProcess: their icon-building code (UVs, quad, tint) is commented out and replaced by hotbarIconPrimitive (1 line significantly edited in each).
- menusInputProcess: when the Geometry button is pressed, all 10 HUD icons are rebuilt with hotbarIconPrimitive and the HUD mesh is marked dirty.
- Commented-out lines had their old Entry 36 tags stripped, so 14 added lines and 1 significantly edited line counted in Entry 36, and 1 added line counted in Entry 33, no longer appear under those entries. Their counts are left as they were.
- Compiled the three changed .cpp files and ran a full build (cube_parameters.hpp is widely included): no errors, and no warnings from this change.
- Not done: untested in game. The hotbar update used to tint every cube; it now skips the tint for cubes with an overlay, like the HUD init always did. Liquids placed as halves still don't spread sideways on flat ground (Cube Wave is commented out).

Entry 38 - Grass Overlay On Inventory And HUD Icons

Date: 2026-11-24

Files: app/app_single/single_level/level_ui.cpp (new iconTextureFace and setGrassOverlayIcon, hotbarIconPrimitive, initializeInventoryMenu_Creative, initializeHudMenu_Creative), engine/engine_object/menu.hpp and menu.cpp (new Menu::setTextureUnit)

TL;DR: Grass-covered soil icons showed plain untinted dirt, because icons used the front texture and skipped the tint for cubes with an overlay, and the menu shaders never sampled the overlay atlas. Full grass icons now show the tinted grass-side overlay over the dirt; half (slope) grass icons are a triangle of the tinted grass top with no dirt.

Lines: 24 added, 4 significantly edited, 0 slightly edited, 4 removed.

Changes:
- Menu::setTextureUnit(sampler_name, unit): new public method that points a sampler in the menu's own shader at a texture unit (m_shader is private). The inventory and creative HUD menus point u_texture_3 at unit 2, where level_render.cpp binds the overlay atlas. Before this, the menu shaders' u_texture_3 defaulted to unit 0 (the block atlas). That was harmless only because no menu vertex had overlay bits set.
- iconTextureFace(cube_parameters, place_half): returns 0 (top) for a grass soil drawn as a slope, otherwise 2 (front). The inventory loop and hotbarIconPrimitive use it to pick the icon's texture (1 line significantly edited in each).
- setGrassOverlayIcon(icon, cube_parameters, place_half): for a full grass soil icon quad (top left, bottom left, bottom right, top right), sets the overlay indices to overlay atlas cell u 0-1, v 14-15, with the grass along v = 15 (the top of the icon). Checked against overlay_atlas.png: the grass-side cell is the top-left 12x12 pixels, and atlases load flipped, so that is v index 14-15. It runs before setHalfIcon in both icon builders.
- Tint: both icon builders now tint Overlay::GrassSide cubes as well as Overlay::NONE ones (1 line significantly edited in each). With an overlay, the shader tints only the overlay (the dirt stays untinted). For a half icon, which has no overlay, the whole grass top is tinted.
- Not logged, per Michael: the inventory now has Salt, all 12 soil-grass combinations, and 40 new colored Firm-Wood and Hard-Wood planks (new CubeIds appended before COUNT so existing save ids don't shift, with parameters copied from the Soft-Wood colored planks using the FirmPlanks/HardPlanks grayscale textures).
- Full build: no errors, and no warnings from this change.
- Not done: untested in game. Logs (Overlay::LogTop) and spotlights still show their plain front texture, which is how their front face looks in the world anyway. The overlay atlas must stay bound to unit 2 while menus draw; nothing else binds unit 2 today.

Entry 39 - Inventory Category Rows And Spotlight Icon Overlay

Date: 2026-11-24

Files: app/app_single/single_level/level_ui.hpp (INVENTORY_ROW_BREAK, PlayerInventoryCubeIds0/1), app/app_single/single_level/level_ui.cpp (setGrassOverlayIcon, hotbarIconPrimitive, initializeInventoryMenu_Creative, menusInputProcess)

TL;DR: Michael wanted the first inventory tab arranged one category per row, but the inventory was a flat list that wrapped every 20 cubes. The lists can now contain row breaks, the first tab is reorganized into category rows, and spotlight icons show their bulb overlay.

Lines: 19 added, 9 significantly edited, 0 slightly edited, 10 removed.

Changes:
- level_ui.hpp: new INVENTORY_ROW_BREAK (= CubeId::COUNT, never a real cube) marks the start of a new row in an inventory list.
- PlayerInventoryCubeIds0 is reorganized into rows. Per the convention for table edits, these list lines are untagged:
  1. Dirts, the 12 soil-grass combinations, sands, gravel, snow and salt (21 cubes).
  2. Stones.
  3. Ices and Obsidian, then the four liquids.
  4. Powders.
  5. Asteroids and Olivine (newly added to the inventory).
  6. Logs, sticks, planks and the three lush leaves.
  7. Metals, wires, scaffolding and glass.
  8. The four plasmas (not in Michael's list, so they get their own last row).
  No other cube was dropped or added.
- PlayerInventoryCubeIds1 (colors): breaks added at its group boundaries (every 20, then the 13 lights), which is exactly where it already wrapped, so it looks the same.
- initializeInventoryMenu_Creative: a pass before the layout counts the rows and the longest row. row_length becomes the larger of 20 and the longest row (21 on the first tab, 20 on the colors tab), so a category row widens the panel instead of wrapping. The row count replaces the Entry 35 count, which assumed wrapping every 20.
- In the cube loop, a row break makes the next cube start a new row and adds no texture, button or panel. Rows now step on a column counter instead of i % row_length.
- menusInputProcess: row breaks are removed from the list before matching buttons, because m_buttons has one button per cube. Without this, hovering or clicking past a break would pick the wrong cube. Added #include <algorithm> for std::remove.
- Spotlight icons: setGrassOverlayIcon (Entry 38) now also handles Overlay::SpotlightBulb, which uses overlay atlas cell u 3-4 (the same cell the world mesh uses for the bulb face). The grass cell is still u 0-1. Logs get no overlay, since their rings are only on the top and bottom. Both icon builders now tint SpotlightBulb cubes, so the Red Spotlight's bulb is red (with an overlay, the shader tints only the overlay).
- Full build: no errors, and no warnings from this change.
- Not done: untested in game. The first tab's panel is one column wider than the colors tab's. The function is still named setGrassOverlayIcon although it now handles spotlights too.

Entry 40 - Side Face Sunlight From Sun Angle

Date: 2026-11-24

Files: app/app_single/single_world/world_lighting.cpp (updateNaturalLighting_Global), app/app_single/single_world/world_parameters.hpp (WorldParameters, one preset)

TL;DR: Sunsets and sunrises weren't in sync with the chunks darkening. Each side face only started fading when the sun crossed into its quadrant (at the horizon), and the fade was a frame-counted step timer shared by all 16 updateLight calls, so it ticked several times per frame and alternated between the faces that were changing. Each side face's light level now comes straight from the sun angle, fading over a fixed band of rotation centered on its horizon.

Lines: 16 added, 0 significantly edited, 0 slightly edited, 16 removed.

Changes:
- updateNaturalLighting_Global: a new faceLevel(noon_angle) lambda measures how far the sun is from a face's noon (0-180 degrees, using std::remainder). The lit fraction is 1 until sunset_degrees / 2 before the horizon (90 degrees from noon), falls linearly to 0.5 at the horizon and to 0 sunset_degrees / 2 after it. It is mapped to MINIMUM_LIGHT_LEVEL..MAX_LIGHTING_LEVEL and rounded, so the light still moves in whole levels.
- The noon angles match the existing quadrants: xPos 0, zPos 90, xNeg 180, zNeg 270. The four side face levels are set from faceLevel after the quadrant ifs.
- The 16 NaturalGlobal::updateLight calls in the quadrant branches are commented out. The branches still set illuminated_world_faces, and the polar (yPos/yNeg) levels are unchanged.
- Because each fade is a band of rotation rather than a frame count, every sunset and sunrise takes the same time, it doesn't depend on frame rate, and the levels are correct immediately after loading or teleporting.
- world_parameters.hpp: new float sunset_degrees = 20 (about 67 s on a 1200 s day). The preset that set sunset_step_size = 1000 also gets sunset_degrees = 50, which is about its old fade length at 60 fps on its 1200 s day. sunset_step_size, world_state.sunset_timer and NaturalGlobal::updateLight are now unused but left in place.
- Added #include <algorithm> and <cmath> to world_lighting.cpp.
- Full build: no errors, and no warnings from this change.
- Not done: untested in game. The sky color still follows illuminated_world_faces (Michael is reworking it). Reading the same face level, or the lit fraction, would keep the two in sync. Each fade is centered on the horizon; to finish dark at the horizon instead, change the 90.0f + fade_degrees * 0.5f in the lambda to 90.0f.

Entry 41 - Sky Color And Stars From The Sun Angle

Date: 2026-11-24

Files: app/app_single/single_world/world_lighting.cpp (updateSkyLighting, updateNaturalLighting_Global), world_lighting.hpp (declaration), app/app_single/single_screen/screen.hpp (SimulationData), app/app_single/single_level/level_update.cpp (worldUpdates), app/app_single/single_level/level_render.cpp (star opacity)

TL;DR: The sky blend used a frame timer that reset when the sun crossed the horizon, so twilight peaked 2000 frames after sunset instead of at it, and the stars switched on and off with is_night. At level start, updateSkyLighting runs before updateNaturalLighting_Global in the frame, so it read the default illuminated faces, and the timer reset made the sky blend in from the wrong color. The sky now comes from the sun angle every frame, using the same band as the chunk lighting (Entry 40), and the stars fade with it.

Lines: 29 added, 3 significantly edited, 0 slightly edited, 50 removed.

Changes:
- updateSkyLighting computes the local sun angle itself (same 2 lines as updateNaturalLighting_Global), so it doesn't depend on update order. The level's first frame is correct without immediate_light.
- On a side face it computes the player's face's lit fraction with the same formula and band as faceLevel: sunset_degrees, centered on the horizon, with noon angles xPos 0, zPos 90, xNeg 180 and zNeg 270. Polar faces are 1 or 0 by season (yPos lit in northern spring/summer, yNeg otherwise), as before.
- Sky color: night -> twilight for lit fractions 0-0.5, and twilight -> day for 0.5-1. Pure twilight is at 0.5, exactly when the sun is on the horizon, and the blend begins sunset_degrees / 2 before it.
- New output r_night_amount = 1 - lit fraction, stored in SimulationData::night_amount (signature, declaration and call: 3 lines significantly edited). is_night is now lit fraction < 0.5.
- The old frame-timer body (lerpSkyColor, time_to_transition_color, and the day/night branches) is commented out.
- Removed the timer reset at the end of updateNaturalLighting_Global: the previous_illuminated_world_faces check, its std::cout, and the time_since_sky_color_change_start reset (commented out). The two world_state fields are left unused.
- level_render.cpp: the star opacity's day and night values (the same thickness and object_opacity_in_sky formulas as before) are blended by night_amount instead of switched by is_night, so stars fade in and out through twilight.
- Full build: no errors, and no warnings from this change.
- Not done: untested in game. Polar faces still switch instantly when the season changes. immediate_light is still used by NaturalGlobal::updateLight, which is now unused.

Entry 42 - Camera Jitter From World Rotation (Float Precision)

Date: 2026-11-24

Files: app/app_assets/shaders/voxelverse.vert (main), app/app_single/single_level/level_render.cpp (setWorldContext, new setChunkPivot, renderChunks_Opaque, renderChunks_Translucent)

TL;DR: The camera jittered slightly as the world rotated. The vertex shader rotates chunk vertices in 32-bit floats around the world center, so every vertex was rotated as a ~world-radius (~5000 cube) vector, where a float is only accurate to ~0.0005 cubes. Each vertex rounded differently every frame. The rotation angle was also sent as an ever-growing float, so its precision kept worsening with play time (after ~10 days of a 1200 s rotation, one float step of the angle is ~0.02 cubes at the surface). Chunks now rotate around the player, and the angle is wrapped.

Lines: 12 added, 2 significantly edited, 0 slightly edited, 2 removed.

Changes:
- voxelverse.vert: world_position = a_center + rotated_position + a_shift is now rotated_position + (a_center + a_shift). For every existing use the result is the same, but the two large uniforms cancel each other before the small rotated vector is added, so it keeps its precision.
- New Render::setChunkPivot(world, player, shaders), called right after setWorldContext in renderChunks_Opaque and renderChunks_Translucent:
  - a_center = the player's world position, rounded to float exactly as the shader receives it.
  - a_shift = levelPosition_From_WorldPosition(pivot) - player level position - pivot, computed in doubles.
  - The shader computes pivot + R(vertex - pivot) + a_shift = R(vertex) + world level position - player level position, the same as before, but the rotated vectors are now at most render-distance long. The pivot's position after rotation comes from the existing CPU transform, so the GPU and CPU agree by construction.
- Both chunk passes reset a_center to 0 at the end, because the LOD, sky, ring, depth and atmosphere draws rotate around the world center. The later passes set their own a_shift through setWorldContext.
- setWorldContext: a_rotation_speed is now std::remainder(world_rotation_radians, 2 pi), so the float angle stays within [-pi, pi] (this also helps the current world's LOD mesh). The LOD passes that set their own time-based angles are unchanged.
- Full build: no errors, and no warnings from this change. The updated shader is copied into the build by the asset step.
- Not done: untested in game. What remains is a shift of up to about one float step of the pivot (~0.0005 cubes), the same for every vertex in a frame, so the world can no longer wobble relative to itself. The time-based LOD angles (time_elapsed * 2 pi / orbit_period) still grow without bound, but those meshes are far away.

Entry 43 - Side Slope Placement Direction

Date: 2026-11-24

File: app/app_single/single_player/player_interact.cpp (placeCube)

TL;DR: Michael added slope placement modes (Up, Down, Side). In Side mode, slope_direction came from a fixed cycle over facing_direction (x -> z, y -> x, z -> y), which can return the world face's own up axis. Looking along z on a y-up face, for example, gave yPos, so "Side" placed an ordinary floor or ceiling ramp. Side now uses the horizontal axis perpendicular to both the up axis and the facing axis.

Lines: 5 added, 0 significantly edited, 0 slightly edited, 8 removed.

Changes:
- The Side branch's switch is commented out. slope_direction is now the one axis whose component is 0 in both up_offset and the facing direction's offset (the side axis for whichever world face the cube is on). Its sign follows the player's look along that axis (facing, with only the up component removed), so the slope's two full faces are the far side and the side the player is looking toward, and its open face points back across the player's line of sight. When the look is exactly along the facing axis, the positive side is used.
- The Up and Down modes were already correct (Up: full faces below and on the far side, a ramp rising away; Down: above and on the far side, the upside-down version) and are unchanged.
- getSlopeOrientation_From_AxisDirections only gets two distinct axes now, so every result is one of its 4 vertical orientations.
- Compiled player_interact.cpp: no errors, and no warnings from this change.
- Not done: untested in game. If the side slope should face the other way (full face on the side the player looks away from), flip the two comparisons from >= to <.

Entry 44 - Slope Faces Culled Or Darkened Next To Solid Blocks

Date: 2026-11-25

File: app/app_single/single_chunk/4_chunk_mesh.cpp (meshChunk border branch, createAndAppendPrimitives)

TL;DR: Two causes. In meshChunk's chunk-border branch, a face was culled against any opaque non-slope neighbor even when the cube itself was a slope (the interior branch already checked cube_is_not_slope), so slanted faces vanished next to solid blocks across chunk borders. And a slope's slanted face took its light from the cell in its cube-face direction; when that cell was solid, the face was lit from the solid block and drawn dark, although it also opens into the cell opposite its second full face.

Lines: 17 added, 10 significantly edited, 0 slightly edited, 10 removed.

Changes:
- meshChunk border branch: the cull condition now includes && cube_is_not_slope, as in the interior branch. The border branch also gets the interior branch's check that culls a face against a neighboring slope's full faces (4 lines), so the two branches use the same slope rules. That check only removes hidden faces.
- createAndAppendPrimitives picks a light source cell, which is normally the cube-face neighbor as before. For a slope's slanted face (the face opposite its first full axis, confirmed against slopeFacePrimitives) whose cube-face neighbor is opaque, it uses the cell opposite the slope's second full face instead, the other side the slant opens into. It's looked up with p_cubeDataUnique_From_PositionInWorld, which works across chunks, and falls back to the cube-face neighbor if that chunk isn't loaded.
- The lighting block reads from the chosen cell: the artificial light, the fluorescent blue write, the six attenuatedNaturalLight values and smooth lighting's original_level (9 lines significantly edited, old lines commented out).
- Compiled 4_chunk_mesh.cpp: no errors or warnings.
- Not done: untested in game. smoothLighting's per-vertex sampling (Entry 30) still gives occlusion 3 to vertices whose sample cell is solid, so the slanted face can still be slightly darker at a corner where it meets a wall. If the face is open on both sides, the cube-face cell is still used even when the other one is brighter.

Entry 45 - lightChunk Null Neighbor Crash

Date: 2026-11-25

File: app/app_single/single_chunk/3_chunk_lighting.cpp (lightChunk)

TL;DR: Loading a saved level full of light blocks crashed in lightChunk. For each cube's neighbor, lightChunk fetched the neighbor's state with p_cubeDataUnique_From_PositionInWorld, which returns nullptr when the neighbor is outside the world or its chunk isn't generated yet. The line right after the null check dereferenced it anyway. Saved edited chunks can be lit before all their neighbors exist, which makes this likely when loading.

Lines: 0 added, 1 significantly edited, 0 slightly edited, 1 removed.

Changes:
- exposed_cube_next_to_unexposed now starts with !neighbor_cube_not_generated, so a missing neighbor is skipped instead of dereferenced. The rest of the block already handled missing neighbors (add_exposure is false when the neighbor isn't generated), and exposed cubes on a world edge are still queued through exposed_cube_on_world_edge.
- Compiled 3_chunk_lighting.cpp: no errors, and no warnings from this change.
- Not done: untested against Michael's save. The crash report had no exception type, so this was the most likely cause rather than a confirmed one. A missing neighbor no longer queues light from that side when the chunk is lit; the neighbor chunk's own lightChunk handles that edge once it's generated.

Entry 46 - GCC (mingw-w64) Compatibility For The Windows Build

Date: 2026-11-25

Files: app/app_single/single_cube/cube_parameters.hpp, engine/engine_utility/data.hpp, app/app_single/single_chunk/1_chunk_generate.cpp, app/app_single/single_world/world_start.cpp, app/app_single/single_cube/cube_physics.cpp

TL;DR: The Windows build is cross-compiled with mingw-w64 GCC, which is stricter than Apple clang: it needs designated initializers in declaration order, rejects duplicate and nested designators, and doesn't pull in some standard headers indirectly. The code relied on clang's leniency, so the Windows build failed. None of these changes alter behavior.

Lines: 3 added, 4 significantly edited, 0 slightly edited, 4 removed.

Changes:
- cube_parameters.hpp: added #include <array> (is_solid) and #include <optional> (cube_texture).
- engine/engine_utility/data.hpp: added #include <cstdint> (std::uint64_t, DATA_MAX_ELEMENTS).
- 1_chunk_generate.cpp and world_start.cpp: in the SampledData initializers, .material_sample moved below .climate_fields to match the declaration order in chunk_generate.hpp.
- cube_physics.cpp (addFloodFillCube): in the FloodFillElement initializer, .element_steps now comes before .element_is_grounded, the declaration order in world_state.hpp.
- cube_physics.cpp (line 59): removed the nested designator .adjacent_cube_state.cube_id from the AdjacentCubeData initializer. Nested designators are a clang-only extension, and the next designator (.adjacent_cube_state = r_neighbor_cube_data_unique) overwrote it anyway. This was the source of the initializer-override warning in the Mac build.
- Related but not tagged (Michael asked for no log at the time): the world presets in world_parameters.hpp, including the nested world_materials and continent_parameters lists, were put in declaration order, and Pladen V's duplicate .lod / .use_continents / .use_rivers were removed (both copies had the same values). A script confirmed that all 2293 preset field values are identical before and after.
- Builds: the macOS dev build compiles. The Windows build (other/test_builds/windows_application CMakeLists with the mingw-w64 toolchain, built in Claude's scratchpad) compiles with no errors and imports only system DLLs and the Universal C Runtime. Packaged as applications/Voxelverse-Windows/ and applications/Voxelverse-0.0.6-Windows.zip.
- Not done: the Windows build is untested (no Windows machine or Wine available). Saves still go to %LOCALAPPDATA%\Voxelverse\saves and ~/Library/Application Support/Voxelverse/saves; moving them to app_assets/saves needs the utility_paths.hpp change, which Michael hasn't approved.

Entry 47 - Save Each World's Parameters With The Level

Date: 2026-11-25

Files: app/app_single/single_level/level_save.cpp (new parameter serializers, save header, loadLevelHeader; untagged at Michael's request), app/app_single/single_level/level_save.hpp (loadLevelHeader declaration), app/app_single/single_level/level_start.cpp (startLevel)

TL;DR: Loaded levels rebuilt their worlds from the current preset maps (LevelPreset_To_LevelWorldsPresets and WorldPreset_To_WorldParameters_Map) and only restored each world's seed, so changing a preset changed every existing save. Each world's full WorldParameters are now saved in the level header and used instead of the maps when loading.

Lines: 2 added, 5 significantly edited, 0 slightly edited, 6 removed (in level_save.hpp and level_start.cpp; level_save.cpp is untagged).

Changes:
- level_save.cpp (untagged, per Michael):
  - writeData/readData for WorldParameters and the 9 nested structs (MaterialParameters, ErosionParameters, ContinentsParameters, PlateParameters, RiversParameters, CratersParameters, BasicParameters, ClimateParameters, RandomParameters). 221 fields per direction, generated from the struct declarations in declaration order so none are missed, and defined in dependency order so each overload exists before it's used. Field types are numbers, enums, Vector3F (data.hpp), std::string (level_save.cpp) and the nested structs.
  - New save header: SAVE_FORMAT_VERSION (2), level preset, world count, then each world's WorldParameters. This replaces the per-world seeds (the seed is a WorldParameters field). readData(Level) reads past the parameters, because startLevel has already applied them.
  - A file with a different format version is rejected with an error instead of being misread. The version must be bumped whenever a field is added to any of these structs.
  - loadLevelHeader returns std::vector<WorldParameters> instead of std::vector<int> seeds.
- level_save.hpp: loadLevelHeader's declaration matches the new signature.
- startLevel: when loading, worlds_count is the number of saved worlds, each world's parameters are the saved ones (including their seeds), and the preset map is only used for new levels. The seed line only applies to new levels. The orbit-index and orbit/rotation-period lines after the loop are unchanged; they recompute derived values and give the same results.
- Tested: a standalone program linked against level_save.cpp wrote and read all 19 WorldPreset_To_WorldParameters_Map presets. Every one re-serialized to identical bytes and consumed the stream exactly. The full Mac build has no errors and no warnings from this change.
- Not done: untested in game. Existing saves (format 1, with seeds only) are rejected by the version check and must be deleted. Saves now freeze their worlds' parameters, so later preset tweaks don't affect existing saves. world_presets is still looked up for a loaded level, though its result is unused when loading.

Entry 48 - Custom Level From A JSON File

Date: 2026-11-25

Files: new app/app_single/single_level/level_custom.hpp and level_custom.cpp (whole files written by Claude Code, noted in their header comments instead of per-line tags), new app/app_assets/custom/custom_level.json (no tags, per Michael), new app/app_vendor/ (nlohmann/json 3.11.3 and magic_enum 0.9.6, MIT, unmodified), level_start.cpp and level_start.hpp (startLevel), level_parameters.hpp (LevelPreset), screen_title.cpp (preset button)

TL;DR: Michael wanted players to define their own solar system in an editable file shipped next to the game. custom_level.hpp couldn't do this, because a C++ file can't change after the game is compiled. The custom level is now a JSON file (comments allowed) read when a Custom Level is created, with a new "Custom Level" preset on the level-create menu.

Lines: 11 added, 4 significantly edited, 0 slightly edited, 4 removed (tagged lines in existing files; the new files are untagged).

Changes:
- Libraries: nlohmann/json (parsing, comments, line/column errors) and magic_enum (enum <-> name, so "Basalt" becomes CubeId::Basalt with no hand-written tables), both single headers in app/app_vendor/ with their licenses, included by relative path, so no CMake changes. nlohmann's struct macros allow at most 64 fields and MaterialParameters has 70, so the struct code is generated instead.
- level_custom.cpp:
  - to_json/from_json for WorldParameters and its 9 nested structs (221 fields each way), generated from the struct declarations in declaration order.
  - Enums are read and written by name (a "CubeId::" style prefix is accepted too), with MAGIC_ENUM_RANGE_MAX raised to 512 for CubeId's 202 values and nlohmann's numeric enum handling disabled. Vector3F is a [x, y, z] list. Floats are written in their shortest exact form (0.15, not 0.15000000596).
  - Missing fields keep their defaults. Every key is checked against a default-initialized WorldParameters, so a misspelled field is an error instead of being silently ignored.
  - loadCustomLevel() returns the worlds named in "level_worlds", in that order, from the definitions in "worlds". Every problem throws a message naming the world and the field (or the line and column for syntax errors), which main's existing fatal-error dialog shows.
  - customLevelJson() writes the format back out; it was used to produce the default file.
- custom_level.json: generated by compiling the existing custom_level.hpp into a helper program and writing its worlds with customLevelJson, so values such as 70.0f / 200.0f were evaluated by the compiler. The three worlds (Custom Sun, Custom Planet, Custom Moon) list every field. Their header comment is rewritten for JSON: instructions, the full Options list (cube types and the WorldLOD, ClimateSet, PolarLightingParameter and LifeParameter names), and notes on light levels and colors.
- level_parameters.hpp: LevelPreset::Custom, appended last so saved preset numbers don't change.
- screen_title.cpp: the Preset button cycles Sel System -> Rigel System -> Custom Level, and its label shows "Custom Level".
- startLevel: a new Custom level loads its worlds with loadCustomLevel(). The preset map is now only looked up for new non-custom levels; previously it was looked up unconditionally, which would have thrown for a saved Custom level because Custom has no entry in LevelPreset_To_LevelWorldsPresets. Saved Custom levels load from their saved parameters (Entry 47), so editing the JSON only affects new levels.
- Tested:
  - The generated file loads back into worlds whose JSON is identical to custom_level.hpp's.
  - A typo'd field, a bad cube name, a missing comma, an unknown world name and a wrong value type each give a clear message.
  - A "CubeId::" prefix and comments are accepted.
  - Full Mac and Windows (mingw GCC) builds have no errors and no warnings from this change.
- Not done: untested in game (creating a Custom level through the menu). custom_level.hpp is still in app/app_assets/custom and is copied into builds; it can be deleted now that the JSON replaces it. Assets are only copied into build-release when the game relinks, so custom_level.json was copied there by hand this time.

Entry 49 - macOS App Bundle With Assets Beside It

Date: 2026-11-25

File: app/app_single/single_main.cpp (chdirToExecutableDirectory, main). Also new, outside app/ and engine/: other/scripts/package_applications.sh and other/AppIcon.icns.

TL;DR: The macOS build shipped as a bare executable, which macOS opens through Terminal. Michael wanted a real Voxelverse.app while keeping the editable asset folders next to it (option B). The game used to look for assets inside the bundle (Contents/Resources); it now looks in the folder that contains the .app, and shows an explanatory dialog if the assets can't be found.

Lines: 6 added, 1 significantly edited, 0 slightly edited, 2 removed.

Changes:
- chdirToExecutableDirectory (macOS): when running inside a .app, it changes to ../../.. (from Voxelverse.app/Contents/MacOS to the folder containing the .app) instead of ../Resources. Outside a bundle, such as dev builds in build-release, nothing changes.
- main: after setting the working folder, if app/app_assets doesn't exist, it shows the existing fatal-error dialog explaining that the asset folders must stay next to the game, and that on macOS a just-downloaded copy should be moved with Finder (for example into Applications) before opening, then exits. This covers macOS App Translocation: an unnotarized downloaded app that hasn't been moved runs from a hidden read-only copy where the folders beside it can't be seen. It applies on every platform.
- other/scripts/package_applications.sh (new): builds Release for macOS and Windows (mingw-w64) and packages applications/Voxelverse-macOS/ (Voxelverse.app with Info.plist, the AppIcon.icns from the earlier mac_application test build, libglfw.3.dylib in Contents/MacOS for the @executable_path rpath, ad-hoc signed and verified) and applications/Voxelverse-Windows/, each with app/app_assets (plus an empty saves/) and engine/engine_assets copied from the source folders, plus a zip of each.
- Tested: Voxelverse.app launched through `open` (the same path as a double-click) runs with its working folder set to Voxelverse-macOS/. The full Mac and Windows builds have no errors.
- Not done: untested on a downloaded (quarantined) copy, so the App Translocation dialog hasn't been triggered for real. The uninitialized mouse-button arrays in engine/engine_platform/input.hpp (found while testing, not fixed: Michael hasn't approved the change) can still make the game close at launch.

Entry 50 - Saves In app/app_assets/saves

Date: 2026-11-25

File: app/app_single/single_utility/utility_paths.hpp (directory)

TL;DR: Saved levels went to per-user system folders (~/Library/Application Support/Voxelverse/saves on macOS, %LOCALAPPDATA%\Voxelverse\saves on Windows, ~/.local/share/Voxelverse/saves on Linux). Michael wanted them next to the game in app/app_assets/saves so players can share and import worlds.

Lines: 2 added, 0 significantly edited, 0 slightly edited, 41 removed.

Changes:
- directory() now returns current_path() / "app" / "app_assets" / "saves". At startup chdirToExecutableDirectory sets the working folder to the game's folder (the folder containing Voxelverse.app on macOS, since Entry 49), so this works on every platform. The three platform branches are commented out.
- Everything that uses directory() follows automatically: saving, loading, loadLevelHeader, the title screen's save list and save deletion (screen_title.cpp), and ensureDirectoryExists.
- lodDirectory() is directory().parent_path() / "lods", so the generated world LOD images move with it, from Voxelverse/lods in the system folder to app/app_assets/lods next to the game.
- Rebuilt the dev build and repackaged both platforms with other/scripts/package_applications.sh: no errors.
- Not done: untested in game. Existing saves in ~/Library/Application Support/Voxelverse/saves (New Level.dat, Test hlgs.dat) aren't moved, and they predate the Entry 47 format, so they wouldn't load anyway. Dev runs from build-release now save to build-release/app/app_assets/saves. The build's asset copy doesn't delete them, but deleting the build folder does.

Entry 51 - Find The Asset Folders When macOS Translocates The App

Date: 2026-11-25

File: app/app_single/single_main.cpp (new originalAppPath, chdirToExecutableDirectory, main)

TL;DR: The notarized Mac build downloaded from itch.io showed the "could not find its app/app_assets folder" dialog even though app/ was next to Voxelverse.app. macOS App Translocation runs a quarantined app that hasn't been moved from a hidden read-only copy (/private/var/folders/.../AppTranslocation/...). Notarization doesn't prevent this, and moving the enclosing folder doesn't reliably stop it. The game looked for its folders beside the hidden copy. It now asks macOS for the original location of the .app and uses the folder beside that.

Lines: 40 added, 3 significantly edited, 0 slightly edited, 3 removed.

Changes:
- New originalAppPath(app_path): uses the Security framework's SecTranslocateIsTranslocatedURL and SecTranslocateCreateOriginalPathForURL to map a translocated .app back to its original path. These functions aren't in Apple's public headers (stable since macOS 10.12, and other apps that keep files beside themselves use them), so they and the few CoreFoundation URL functions are looked up at runtime with dlopen/dlsym. CoreFoundation's types are treated as plain pointers, because including CoreFoundation.h pulls in MacTypes.h, whose Point clashes with the project's Point. If anything is missing or the app isn't translocated, the path is returned unchanged.
- chdirToExecutableDirectory (macOS): inside a .app, it now changes to the parent folder of originalAppPath(the .app) instead of ../../.. from the executable. That's identical when not translocated, and it's the real folder (readable and writable, so saves work) when translocated.
- main: the missing-assets dialog no longer tells players to move the folder, since translocation is handled. It remains as a fallback for genuinely missing folders.
- Tested: a copy of the notarized package marked as downloaded (quarantine attribute from Chrome) and opened with `open` ran from /private/var/folders/.../AppTranslocation/.../Voxelverse.app, with its working folder set to the original Voxelverse-macOS folder; it found its assets and kept running. The dev build and both Release builds compile (the Windows build shows the existing WIN32_LEAN_AND_MEAN redefinition warning). Rebuilt, notarized (accepted) and repackaged with other/scripts/package_applications.sh.
- Not done: these are undocumented Apple functions; if a future macOS changes them, the lookup falls back and the missing-assets dialog appears again.

Entry 54 - Make A Fresh Clone Of The Repo Build

Date: 2026-12-31

File: other/CMakeLists.txt (new in the repo), other/cmake/BundleGlfw.cmake (new in the repo), app/app_config.hpp (new in the repo), app/app_vendor/glad/ and app/app_vendor/stb/ (new, vendored), README.md (Prerequisites, Building from source)

TL;DR: A fresh clone of the public repo couldn't build. other/ (the CMake files the README tells you to run) and app/app_config.hpp had never been committed, and glad and stb were read from Game Engine/Voxel Engine/vendor outside the project. That glad was also a macOS-only stub. The build files and dependencies are now in the repo, and one CMakeLists covers macOS, Windows and Linux. Entry 53 is skipped because it's reserved for the uncommitted web-branch work.

Lines: 33 added, 1 significantly edited, 1 slightly edited, 7 removed (other/CMakeLists.txt). Unchanged copies of Michael's files: other/CMakeLists.txt otherwise, other/cmake/BundleGlfw.cmake, app/app_config.hpp. Vendored, unchanged: glad, stb. README: about 15 lines rewritten (README isn't tagged).

Changes:
- other/CMakeLists.txt: copied from the working project (Pixel Planets (C++)/voxelverse/other/). VOXEL_ENGINE_VENDOR_DIR now defaults to app/app_vendor.
- glad: the shared Voxel Engine glad only includes <OpenGL/gl3.h> on Apple and <GL/gl.h> (OpenGL 1.1) elsewhere, and its gladLoadGL() does nothing. The repo now vendors the real glad 2.0.8 loader (gl:core=3.3) that the Windows test build already used (other/test_builds/windows_application/vendor/glad). window.cpp already calls gladLoadGL(glfwGetProcAddress), so macOS now loads GL functions through glad as well.
- stb: stb_image.h and stb_image_write.h copied from the Voxel Engine vendor folder.
- GLFW: find_package(glfw3) moved above add_executable. If GLFW isn't installed, GLFW 3.4 is fetched and built with FetchContent, the same way as the Windows test build.
- Linking: Cocoa and IOKit only on macOS. On Windows: gdi32, plus NOGDI and WIN32_LEAN_AND_MEAN (from the Windows test build). On Linux: CMAKE_DL_LIBS. The old target_link_libraries block is commented out.
- macOS dylib bundling (BundleGlfw.cmake) now runs only when an installed GLFW is used. A fetched GLFW is linked statically, so there is nothing to bundle.
- README: removed the vendoring TODO, marked GLFW as optional, said glad and stb are included, and added Linux and Windows steps, marked untested.
- Tested on macOS: in a fresh clone of the commit, configured, built with Homebrew GLFW, and ran for 6 seconds (the window opened; the only output was the existing "Regular windows do not have icons" GLFW message). The fetch-GLFW fallback (-DCMAKE_DISABLE_FIND_PACKAGE_glfw3=TRUE) also builds, with GLFW linked statically.
- Not done: Windows (MSVC) and Linux builds are untested. The Windows release is still built by other/scripts/package_applications.sh with the mingw toolchain, which isn't in the repo. The README's gameplay GIF TODO was still open (done in Entry 55).

Entry 55 - Add The Gameplay GIF To The README

Date: 2026-12-31

File: docs/media/gameplay.gif (new), README.md (top of page)

TL;DR: The README had a TODO for a gameplay GIF. Made one from Michael's trailer footage and put it where the TODO was.

Lines: 0 code lines. README: one TODO comment replaced with a centered image.

Changes:
- Source: other/trailer_shots/ForVideos/20_leave_aerth_north_pole.mp4 from the 2026-11-28 trailer (in voxelverse_experimental_2026-12-09). It flies from the surface above a river up into space and pulls back to show the cube planet.
- ffmpeg: 2x speed (16 s down to 8 s), 15 fps, 720 px wide, 128-color palette. 3.9 MB.
