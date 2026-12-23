#version 330 core

// From CPU
layout (location = 0) in vec3 a_position;
layout (location = 1) in vec2 a_uv;
layout (location = 2) in uint a_data1;
layout (location = 3) in uint a_data2;

// Uniforms
uniform float a_rotation_speed;
uniform vec3 a_normal = vec3(0.0, 1.0, 0.0);
uniform vec3 a_center = vec3(0.0, 0.0, 0.0);
uniform float a_initial_angle = 0.0;
uniform vec3 a_shift = vec3(0.0, 0.0, 0.0);  // the world's origin 
uniform mat4 u_model = mat4(1.0);
uniform mat4 u_view = mat4(1.0);
uniform mat4 u_projection = mat4(1.0);

// To Fragment Shader
out vec2 v_uv;
out vec3 v_view_position;
flat out uint v_data1;
flat out uint v_data2;
out float v_natural_static[6];
out vec2 v_overlay_uv;
out vec2 v_item_uv;
flat out int v_use_overlay;
flat out int v_use_item;

vec3 rotateAroundAxis(vec3 point, vec3 axis, float angle) {
    float cosine = cos(angle);
    float sine = sin(angle);
    return point * cosine + cross(axis, point) * sine + axis * dot(axis, point) * (1.0 - cosine);
}

// Get Overlay UVs
vec2 getOverlayUVs() {
    float float_u = float((v_data2 >> 16) & 0xFu) * 12.0 / 180.0;  // 180 is the atlas pixel size, 12 is the item texture pixel size
    float float_v = float((v_data2 >> 20) & 0xFu) * 12.0 / 180.0;
    return vec2(float_u, float_v);
}

// Get Item UVs
vec2 getItemUVs() {
    float float_u = float((v_data2 >> 24) & 0xFu) * 12.0 / 180.0;  // 180 is the atlas pixel size, 12 is the item texture pixel size
    float float_v = float((v_data2 >> 28) & 0xFu) * 12.0 / 180.0;
    return vec2(float_u, float_v);
}

void main() {
    float angle = a_initial_angle + a_rotation_speed;  // make this whole thing a uniform, use doubles on cpu, float when uploading
    vec3 local_position = a_position - a_center; // make this whole thing a uniform, use doubles on cpu, float when uploading
    vec3 rotated_position = rotateAroundAxis(local_position, normalize(a_normal), angle);
    /* vec3 world_position = a_center + rotated_position + a_shift; */  // Line removed by Claude Code. (Entry 42)
    vec3 world_position = rotated_position + (a_center + a_shift);  // Line significantly edited by Claude Code. (Entry 42) (same result; the two large uniforms cancel first, so the small rotated vector keeps its precision)
    vec4 view_position = u_view * u_model * vec4(world_position, 1.0);
    
    v_uv = a_uv;
    v_view_position = view_position.xyz;
    v_data1 = a_data1;
    v_data2 = a_data2;
    v_overlay_uv = getOverlayUVs();
    v_item_uv = getItemUVs();

    v_natural_static[0] = float((a_data1 >> 12u) & 0xFu);  // xPos
    v_natural_static[1] = float((a_data1 >> 16u) & 0xFu);  // xNeg
    v_natural_static[2] = float((a_data1 >> 20u) & 0xFu);  // yPos
    v_natural_static[3] = float((a_data1 >> 24u) & 0xFu);  // yNeg
    v_natural_static[4] = float((a_data1 >> 28u) & 0xFu);  // zPos
    v_natural_static[5] = float((a_data2 >> 0u)  & 0xFu);  // zNeg

    uint item_bits = (v_data2 >> 24) & 0xFFu;
    uint overlay_bits = (v_data2 >> 16) & 0xFFu;

    v_use_overlay = int(overlay_bits != 0u);
    v_use_item = int(item_bits != 0u);

    gl_Position = u_projection * u_view * u_model * vec4(world_position, 1.0);
}
