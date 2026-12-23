#version 330 core

// From Vertex Shader
in vec2 v_uv;
in vec3 v_view_position;
flat in uint v_data1;
flat in uint v_data2;
in float v_natural_static[6];
in vec2 v_overlay_uv;
in vec2 v_item_uv;
flat in int v_use_overlay;
flat in int v_use_item;

// Final
out vec4 frag_color;

// Uniforms 
uniform bool use_texture = false;           // true if use texture, false if solid color;
uniform bool u_use_texture_2 = true;  // Line slightly edited by Claude Code. (Entry 20) (off by default so menus/HUD don't get the item overlay; m_cubes_shader turns it on)
uniform bool u_use_texture_3 = true;

uniform sampler2D u_texture;                // the texture
uniform sampler2D u_texture_2;  // unit 1  // Line recommended by Claude Code, implemented by Michael. (Entry 18)
uniform sampler2D u_texture_3;

uniform vec3 u_lod_tint = vec3(0.0, 0.0, 0.0);  // baseline is no tint
uniform float u_lod_tint_strength = 0.0;
uniform vec3 u_tint = vec3(1.0, 1.0, 1.0);  // baseline is no tint
uniform float u_light = 1.0;                // baseline is fully illuminated 
uniform float u_opacity = 1.0;              // baseline is fully opaque
uniform float u_alpha_cutoff = 0.5;         // baseline is no alpha cutoff
uniform bool u_use_sunlight = false;

// Fog Uniforms
uniform float fog_maxdist = 50.0;
uniform float fog_mindist = 20.0;
uniform vec3 fog_colour = vec3(0.4, 0.4, 0.4);
uniform bool u_fog_enabled = false;

// Fog Inverse Uniforms
uniform float fog_inv_maxdist = 50.0;
uniform float fog_inv_mindist = 0.0;
uniform vec3 fog_inv_colour = vec3(0.4, 0.4, 0.4);
uniform bool u_fog_inv_enabled = false;

// Lighting 
const float MAX_SUNLIGHT = 10.0;
const float MINIMUM_LIGHT = 1.0;
uniform int xPos_sun_intensity = 0;
uniform int xNeg_sun_intensity = 0;
uniform int yPos_sun_intensity = 0;
uniform int yNeg_sun_intensity = 0;
uniform int zPos_sun_intensity = 0;
uniform int zNeg_sun_intensity = 0;

uniform bool u_match_unlit_lod_to_sky = false;
uniform bool u_sunlight_affects_opacity = false;

uniform vec3 u_current_sky_color = vec3(0.0);
uniform float u_match_unlit_lod_to_sky_strength = 0.5f;

uniform vec3 u_natural_light_color = vec3(1.0, 1.0, 1.0);
uniform float u_cloud_opacity = 1.0;
uniform float u_atmosphere_thickness = 0.0;

uniform bool u_fade_to_sky = false;

// Get Artificial Light (Color 1-10 Each)
vec3 getArtificialLight() {
    return vec3(
        float((v_data1 >> 0u) & 0xFu),
        float((v_data1 >> 4u) & 0xFu),
        float((v_data1 >> 8u) & 0xFu)
    );
}

// Get Natural Light (Local)
float getNaturalLight_Static_OLD(int world_face) {
    if (world_face == 0) {
        return float((v_data1 >> 12u) & 0xFu);
    } else if (world_face == 1) {
        return float((v_data1 >> 16u) & 0xFu);
    } else if (world_face == 2) {
        return float((v_data1 >> 20u) & 0xFu);
    } else if (world_face == 3) {
        return float((v_data1 >> 24u) & 0xFu);
    } else if (world_face == 4) {
        return float((v_data1 >> 28u) & 0xFu);
    } else if (world_face == 5) {
        return float((v_data2 >> 0u) & 0xFu);
    }
    return 0.0;
}

// Get Natural Light (Local)
float getNaturalLight_Static(int world_face) {
    return v_natural_static[world_face];
}

// Get Natural Light (Global)
float getNaturalLight_Dynamic(int world_face) {
    if (world_face == 0) {
        return float(xPos_sun_intensity);
    } else if (world_face == 1) {
        return float(xNeg_sun_intensity);
    } else if (world_face == 2) {
        return float(yPos_sun_intensity);
    } else if (world_face == 3) {
        return float(yNeg_sun_intensity);
    } else if (world_face == 4) {
        return float(zPos_sun_intensity);
    } else if (world_face == 5) {
        return float(zNeg_sun_intensity);
    }
    return 0.0;
}

// Get Tint 
vec3 getTint() {
    int index = int((v_data2 >> 4u) & 0xFFu);
    vec3 tint = vec3(1.0, 1.0, 1.0);

    switch (index) {
        case 0:
            tint = vec3(1.0, 1.0, 1.0);  // no tint
            return tint;
        case 1:
            tint = vec3(1.0, 1.0, 1.0);  // white
            return tint;
        case 2:
            tint = vec3(0.6, 0.6, 0.6);  // light gray
            return tint;
        case 3:
            tint = vec3(0.3, 0.3, 0.3);  // dark gray
            return tint;
        case 4:
            tint = vec3(0.15, 0.15, 0.15);  // black
            return tint;
        case 5:
            tint = vec3(1.0, 0.0, 0.0);  // red
            return tint;
        case 6:
            tint = vec3(1.0, 0.5, 0.0);  // orange
            return tint;
        case 7:
            tint = vec3(1.0, 1.0, 0.0);  // yellow
            return tint;
        case 8:
            tint = vec3(0.0, 1.0, 0.0);  // green
            return tint;
        case 9:
            tint = vec3(0.0, 1.0, 1.0);  // cyan
            return tint;
        case 10:
            tint = vec3(0.0, 0.5, 1.0);  // azure
            return tint;
        case 11:
            tint = vec3(0.0, 0.0, 1.0);  // blue
            return tint;
        case 12:
            tint = vec3(0.5, 0.0, 1.0);  // purple
            return tint;
        case 13:
            tint = vec3(1.0, 0.0, 1.0);  // magenta
            return tint;
        case 14:
            tint = vec3(1.0, 0.6, 0.8);  // pink
            return tint;
        case 15:
            tint = vec3(0.6, 0.0, 0.15);  // crimson
            return tint;
        case 16:
            tint = vec3(0.0, 0.0, 0.5);  // navy
            return tint;
        case 17:
            tint = vec3(0.9, 0.85, 0.7);  // beige
            return tint;
        case 18:
            tint = vec3(0.28, 0.22, 0.18);  // brown
            return tint;
        case 19:
            tint = vec3(0.14, 0.26, 0.18);  // evergreen
            return tint;
        case 20:
            tint = vec3(0.26, 0.24, 0.14);  // olive
            return tint;

        case 21:
            tint = vec3(0.94, 0.73, 0.49);  // fine sand
            return tint;
        case 22:
            tint = vec3(0.7, 0.7, 0.7);  // glassy dust (light gray)
            return tint;
        case 23:
            tint = vec3(0.6, 0.6, 0.6);  // stoney dust (gray)
            return tint;
        case 24:
            tint = vec3(0.5, 0.5, 0.5);  // carbon dust (dark gray)
            return tint;
        case 25:
            tint = vec3(0.45, 0.42, 0.38);  // ferric dust (brownish-gray)
            return tint;
        case 26:
            tint = vec3(0.95, 0.9, 0.55);  // sulfur dust (pale yellow)
            return tint;
        case 27:
            tint = vec3(0.6, 0.3, 0.2);  // tholin dust (red-brown)
            return tint;
        case 28:
            tint = vec3(0.85, 0.92, 1.0);  // frozen dust (bluish-white)
            return tint;

        case 29:
            tint = vec3(0.25, 0.4, 0.25);  // leaf evergreen (evergreen)
            return tint;
        case 30:
            tint = vec3(0.28, 0.52, 0.23);  // leaf deciduous lush (green)
            return tint;
        case 31:
            tint = vec3(0.56, 0.39, 0.19);  // leaf deciduous dull (autumn orange)
            return tint;
        case 32:
            tint = vec3(0.45, 0.35, 0.25);  // leaf dead (dull brown)
            return tint;
        case 33:
            tint = vec3(0.36, 0.47, 0.24);  // leaf dry lush (yellowish green)
            return tint;
        case 34:
            tint = vec3(0.95, 0.8, 0.2);  // leaf dry dull (autumn yellow)
            return tint;
        case 35:
            tint = vec3(0.3, 0.9, 0.2);  // leaf palm (bright green)
            return tint;

        case 36:
            tint = vec3(0.41, 0.60, 0.27);  // lush grass (green)
            return tint;
        case 37:
            tint = vec3(0.42, 0.5, 0.37);  // dull grass (unsaturated green)
            return tint;
        case 38:
            tint = vec3(0.58, 0.51, 0.39);  // dead grass (unsaturated beige)
            return tint;

        case 39:
            tint = vec3(0.9, 0.8, 0.7);  // soft wood (pale beige)
            return tint;
        case 40:
            tint = vec3(0.84, 0.7, 0.54);  // firm wood (beige)
            return tint;
        case 41:
            tint = vec3(0.47, 0.4, 0.32);  // hard wood (brown-beige)
            return tint;

        default:
            tint = vec3(1.0, 1.0, 1.0);  // no tint
            return tint;
    }
    return tint;
}

// Get World Face
int getWorldFace() {
    int dual = int((v_data2 >> 12u) & 0xFu);
    // int affected = dual / 7;
    int face = dual % 7;
    return face;
}

// Get Natural Light (Affected By)
int getNaturalLight_AffectedBy() {
    int dual = int((v_data2 >> 12u) & 0xFu);
    int affected = dual / 7;
    // int face = dual % 7;
    return affected;
}

// Get Natural Light
float getNaturalLight() {
    float final_level = MINIMUM_LIGHT;

    for (int world_face = 0; world_face < 6; ++world_face) {
        float static_level = getNaturalLight_Static(world_face);  //1-10
        float dynamic_level = getNaturalLight_Dynamic(world_face);  // 1-10

        final_level = max(final_level, max(dynamic_level + static_level - MAX_SUNLIGHT, 0.0));
    }

    return final_level;
}

// Tint Affects Overlay Only (grass side, log, etc.)
bool tintAffectsOverlay() {
    return int((v_data2 >> 4u) & 0xFFu) > 20;
}

// Main Function
void main() {
    vec4 color;
    vec3 ambient_light = vec3(MINIMUM_LIGHT / MAX_SUNLIGHT);
    vec3 sun_color = u_natural_light_color;

    // Normalize From 1-10 -> 0.0-1.0
    vec3 artificial_light = getArtificialLight() / MAX_SUNLIGHT;
    vec3 natural_light = sun_color * (getNaturalLight() / MAX_SUNLIGHT);
    vec3 tint = getTint();

    int affected_by_natural_light = getNaturalLight_AffectedBy();
    int world_face_ = getWorldFace();

    float cloud_alpha = 0.0;

    // Texture ---------------------------------------------------------------
    if (use_texture) {
        color = texture(u_texture, v_uv);

    } else {
        color = vec4(1.0, 1.0, 1.0, 1.0);
    }
    
    // Overlay
    if (u_use_texture_3 && v_use_overlay == 1) {
        vec2 overlay_uv = v_overlay_uv;
        vec4 overlay = texture(u_texture_3, overlay_uv);
        color.a = color.a + overlay.a;
        overlay.rgb *= tint;
        color.rgb = mix(color.rgb, overlay.rgb, overlay.a);
        cloud_alpha = overlay.a * u_cloud_opacity;
    }

    // Alpha ---------------------------------------------------------------
    if (color.a < u_alpha_cutoff) discard;

    // Default Lighting ---------------------------------------------------------------
    if (u_use_sunlight && affected_by_natural_light == 1 && !u_match_unlit_lod_to_sky && !u_sunlight_affects_opacity) {
        color.rgb *= max(ambient_light, max(artificial_light, natural_light));
        if (v_use_overlay == 0) color.rgb *= tint;
        // Color affected by artificial light, natural light, and tint
        // note, this may cause all things to be black if tint isn't defined 

    // Lighting (Match To Sky Color) ---------------------------------------------------------------
    } else if (u_match_unlit_lod_to_sky) {
        float ambient_opacity = MINIMUM_LIGHT / MAX_SUNLIGHT;
        float sunlight_opacity = float(getNaturalLight_Dynamic(world_face_)) / MAX_SUNLIGHT;
        sunlight_opacity *= (1.0 - u_atmosphere_thickness);

        float visibility = clamp((sunlight_opacity - ambient_opacity) / (1.0 - ambient_opacity), 0.1, 1.0);  // Line recommended by Claude Code, implemented by Michael. (Entry 19)
        vec3 illuminated_color = color.rgb * max(ambient_opacity, sunlight_opacity);
        float maximum_planet_visibility = 0.5;  // this acts as atmosphere thickness, attenuating visibility of moons in sky

        color.rgb = mix(u_current_sky_color, illuminated_color, visibility * u_match_unlit_lod_to_sky_strength);

    // Lighting (Opacity) 
    } else if (u_sunlight_affects_opacity) {
        float ambient_opacity = MINIMUM_LIGHT / MAX_SUNLIGHT;
        float sunlight_opacity = float(getNaturalLight_Dynamic(world_face_)) / MAX_SUNLIGHT;
        //color.a *= max(ambient_opacity, sunlight_opacity);
        
        float sunlight = max(ambient_opacity, sunlight_opacity);
        color.rgb *= mix(artificial_light, vec3(1.0), cloud_alpha);
        color.rgb *= sunlight * u_natural_light_color;
    
    // Not Affected By Natural Light
    } else {
        color.rgb *= artificial_light;  // for colored glowing blocks, artificial_light here would have to be white
        if (v_use_overlay == 0) color.rgb *= tint;
    }

    // Item
    if (u_use_texture_2) {
        if (v_use_item == 1) {  // Line recommended by Claude Code, implemented by Michael. (Entry 18)
            vec2 item_uv = v_item_uv;  // Line recommended by Claude Code, implemented by Michael. (Entry 18)
            vec4 overlay = texture(u_texture_2, item_uv);  // Line recommended by Claude Code, implemented by Michael. (Entry 18)
            overlay.rgb *= max(ambient_light, max(artificial_light, natural_light));
            color.a = color.a + overlay.a;
            color.rgb = mix(color.rgb, overlay.rgb, overlay.a);
        }
    }

    // Shader Values (Mesh Global, Not Vertex Local)
    color.rgb *= u_tint;  // tint for the entire mesh
    if (u_lod_tint_strength > 0.0 && !u_match_unlit_lod_to_sky) {  // Line recommended by Claude Code, implemented by Michael. (Entry 4)
        float ambient_opacity = MINIMUM_LIGHT / MAX_SUNLIGHT;  // Line recommended by Claude Code, implemented by Michael. (Entry 4)
        float sunlight_opacity = float(getNaturalLight_Dynamic(world_face_)) / MAX_SUNLIGHT;  // Line recommended by Claude Code, implemented by Michael. (Entry 4)
        float atmosphere_alpha = u_lod_tint_strength * max(ambient_opacity, sunlight_opacity) * (1.0 - cloud_alpha);  // Line recommended by Claude Code, implemented by Michael. (Entry 4)
        color.rgb = mix(color.rgb, u_lod_tint, atmosphere_alpha);  // Line recommended by Claude Code, implemented by Michael. (Entry 4)
    }  // Line recommended by Claude Code, implemented by Michael. (Entry 4)
    color.rgb *= u_light;  // light for the entire mesh
    color.a *= u_opacity;  // opacity for the entire mesh

    if (u_fade_to_sky) color.rgb = mix(u_current_sky_color, color.rgb, u_opacity);

    // Fog Inverse
    if (u_fog_inv_enabled) {
        float dist = length(v_view_position.xyz);
        float fog_factor = clamp((fog_inv_mindist - (dist * dist)) / (fog_inv_mindist - (fog_inv_maxdist * fog_inv_maxdist)), 0.0, 1.0);
        color.rgb = mix(fog_inv_colour, color.rgb, fog_factor);
    }

    // Fog
    if (u_fog_enabled) {
        float dist = length(v_view_position.xyz);
        float fog_factor = clamp((fog_maxdist - dist) / (fog_maxdist - fog_mindist), 0.0, 1.0);
        color.rgb = mix(fog_colour, color.rgb, fog_factor);
    }

    frag_color = color;
}
