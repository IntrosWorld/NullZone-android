precision mediump float;

varying vec2 fragTexCoord;
varying vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

void main() {
    vec4 texel = texture2D(texture0, fragTexCoord);
    gl_FragColor = mix(texel * colDiffuse * fragColor, vec4(1.0, 1.0, 1.0, texel.a), 0.75);
}
