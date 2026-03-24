#version 330

in vec2 fragTexCoord;
in vec4 fragColour;

uniform vec2 resolution;
uniform vec2 centre;
uniform float time;

const float speed = 50.0;

const int spacing = 60;
const int lineWidth = 3;
const float radius = 0.35;

const vec3 lineColour = vec3(156, 23, 59) / 255.0;

out vec4 finalColour;

mat2 rotate(float a) {
    float s = sin(a);
    float c = cos(a);
    return mat2(c, -s, s, c);
}

void main()
{
    vec2 uv = gl_FragCoord.xy / resolution;
    vec2 centreUV = centre / resolution;

    float aspect = resolution.x / resolution.y;
    vec2 diff = uv - centreUV;
    diff.x *= aspect;

    float dist = length(diff);

    vec2 pixel = gl_FragCoord.xy;
    vec2 centered = pixel - resolution * 0.5;
    centered = rotate(radians(45.0)) * centered;
    centered += vec2(time * speed, 2 * time * speed);
    vec2 rotatedPixel = centered + resolution * 0.5;
    vec2 grid = mod(rotatedPixel, spacing);
    float distX = min(grid.x, spacing - grid.x);
    float distY = min(grid.y, spacing - grid.y);

    float lineX = step(distX, lineWidth);
    float lineY = step(distY, lineWidth);

    float line = max(lineX, lineY);
    float fade = 1.0 - smoothstep(0.0, radius, dist);
    float glow = exp(-5.0 * dist);

    float alpha = min(0.6, max(line * fade, 0.2));

    finalColour = vec4(lineColour * (line + glow * 0.6), alpha);
}