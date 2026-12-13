#version 330
// Fragment shader: runs once per pixel. One "sun" plus a little fill light.
in vec2 fragTexCoord;
in vec4 fragColor;
in vec3 fragNormal;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

out vec4 finalColor;

void main()
{
    vec3 sunDirection = normalize(vec3(0.74, 0.50, 0.45));  // same as util/Lighting.h
    float diffuse = max(dot(normalize(fragNormal), sunDirection), 0.0);
    float light = 0.38 + 0.75 * diffuse;                  // ambient + direct

    vec4 base = texture(texture0, fragTexCoord) * colDiffuse * fragColor;
    finalColor = vec4(base.rgb * light, base.a);
}
