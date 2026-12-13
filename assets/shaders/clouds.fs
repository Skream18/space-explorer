#version 330
// Cloud layer: brightness of the texture decides how solid the cloud is.
in vec2 fragTexCoord;
in vec3 fragNormal;

uniform sampler2D texture0;
uniform vec3 sunDirection;

out vec4 finalColor;

void main()
{
    vec4 t = texture(texture0, fragTexCoord);
    float cover = t.a * dot(t.rgb, vec3(0.333));
    float diffuse = max(dot(normalize(fragNormal), sunDirection), 0.0);
    finalColor = vec4(vec3(0.08 + diffuse), cover * 0.9);
}
