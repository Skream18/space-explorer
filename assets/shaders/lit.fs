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

    // Our models are all marked "opaque", so a texture's transparency means
    // "how much of the picture covers the base colour" (like a sticker). For
    // ordinary textures that is 100%, so nothing changes; NASA's booster uses
    // it to put its markings on a white body.
    vec4 picture = texture(texture0, fragTexCoord);
    vec3 base = mix(colDiffuse.rgb, picture.rgb * colDiffuse.rgb, picture.a) * fragColor.rgb;
    finalColor = vec4(base * light, 1.0);
}
