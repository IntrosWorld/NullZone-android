precision mediump float;

varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform vec2 resolution;

void main() {
    vec2 uv = fragTexCoord - vec2(0.5);
    float edge = smoothstep(0.28, 0.78, length(uv));
    gl_FragColor = vec4(0.0, 0.0, 0.0, edge * 0.75) * fragColor;
}
