#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec2 resolution;       // (renderWidth, renderHeight)
uniform vec2 shockwaveCenter = vec2(0.5, 0.5);  // Center of the shockwave in UV coordinates (0-1)
uniform float time = 3.0;            // Time since shockwave started (0.0 to 1.0)
uniform float strength = 0.2;  // Distortion strength
uniform float frequency = 10.0; // Number of wave rings
uniform float speed = 2.5;    // Expansion speed

const float thickness = 0.005;
const float smoothing = 0.1;
const float falloffFactor = 1.8;

out vec4 finalColor;

void main() {
    vec2 uv = fragTexCoord;
    float ratio = resolution.x / resolution.y;
    vec2 scaledUV = (uv - vec2(0.5, 0)) * vec2(ratio, 1.0) + vec2(0.5, 0);
    vec2 disp = normalize(scaledUV - shockwaveCenter);
    
    float size = time * speed;

    float mask = length(scaledUV - shockwaveCenter);
    mask = (1.0 - smoothstep(size - smoothing, size, mask)) * smoothstep(size - smoothing - thickness, size - thickness, mask);
    
    float falloff = 0.1 / (-0.4 + falloffFactor * time);
    
    if (time > 0.0 && time < 3.0) {
        finalColor = texture(texture0, uv + disp * mask * strength * falloff);
    } else {
        finalColor = texture(texture0, uv);
    }
}
