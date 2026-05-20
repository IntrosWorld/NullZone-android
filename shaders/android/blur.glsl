precision mediump float;

varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform vec2 resolution;
uniform float strength;

void main() {
    vec2 texel = 1.0 / resolution;
    float radius = max(strength, 1.0);
    vec4 color = texture2D(texture0, fragTexCoord) * 0.30;
    color += texture2D(texture0, fragTexCoord + vec2(texel.x * radius, 0.0)) * 0.14;
    color += texture2D(texture0, fragTexCoord - vec2(texel.x * radius, 0.0)) * 0.14;
    color += texture2D(texture0, fragTexCoord + vec2(0.0, texel.y * radius)) * 0.14;
    color += texture2D(texture0, fragTexCoord - vec2(0.0, texel.y * radius)) * 0.14;
    color += texture2D(texture0, fragTexCoord + texel * radius) * 0.12;
    color += texture2D(texture0, fragTexCoord - texel * radius) * 0.12;
    gl_FragColor = color * colDiffuse * fragColor;
}
