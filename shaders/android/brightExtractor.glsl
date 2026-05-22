precision mediump float;

varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

void main() {
    vec4 texel = texture2D(texture0, fragTexCoord) * colDiffuse * fragColor;
    float brightness = max(max(texel.r, texel.g), texel.b);
    gl_FragColor = (brightness > 0.45) ? texel : vec4(0.0, 0.0, 0.0, texel.a);
}
