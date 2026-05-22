precision highp float;

varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform vec2 resolution;
uniform vec2 centre;
uniform float time;

void main() {
    float speed = 50.0;
    float spacing = 60.0;
    float lineWidth = 2.5;
    float radius = 0.35;

    vec2 uv = gl_FragCoord.xy / resolution;
    vec2 centreUV = centre / resolution;
    vec2 diff = uv - centreUV;
    diff.x *= resolution.x / resolution.y;
    float dist = length(diff);

    float angle = radians(45.0);
    float s = sin(angle);
    float c = cos(angle);
    mat2 rot = mat2(c, -s, s, c);

    vec2 pixel = gl_FragCoord.xy;
    vec2 centered = pixel - resolution * 0.5;
    centered = rot * centered;
    centered += vec2(time * speed, 2.0 * time * speed);
    vec2 rotatedPixel = centered + resolution * 0.5;

    vec2 grid = mod(rotatedPixel, spacing);
    float distX = min(grid.x, spacing - grid.x);
    float distY = min(grid.y, spacing - grid.y);
    float line = 1.0 - smoothstep(lineWidth, lineWidth + 1.5, min(distX, distY));
    float fade = 1.0 - smoothstep(0.0, radius, dist);
    float glow = exp(-5.0 * dist);

    vec3 color = vec3(156.0, 23.0, 59.0) / 255.0;
    float alpha = min(0.6, max(line * fade, 0.16));
    gl_FragColor = vec4(color * (line + glow * 0.6), alpha) * fragColor;
}
