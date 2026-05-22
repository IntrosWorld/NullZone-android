precision mediump float;

varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform vec2 resolution;
uniform vec2 shockwaveCenter;
uniform float time;

void main() {
    vec2 uv = fragTexCoord;
    vec2 diff = uv - shockwaveCenter;
    float dist = length(diff);
    float wave = smoothstep(time, time + 0.035, dist) - smoothstep(time + 0.035, time + 0.075, dist);
    vec2 dir = dist > 0.001 ? normalize(diff) : vec2(0.0);
    gl_FragColor = texture2D(texture0, uv + dir * wave * 0.018) * colDiffuse * fragColor;
}
