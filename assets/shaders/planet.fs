#version 330
// Planet surface: sunlight (diffuse + specular + ambient) and a soft coloured rim.
in vec2 fragTexCoord;
in vec3 fragNormal;
in vec3 fragPosition;

uniform sampler2D texture0;
uniform vec3 sunDirection;
uniform vec3 viewPos;
uniform vec3 rimColor;
uniform float shine;     // how glossy (oceans on Earth)

out vec4 finalColor;

void main()
{
    vec3 n = normalize(fragNormal);
    vec3 v = normalize(viewPos - fragPosition);
    vec3 base = texture(texture0, fragTexCoord).rgb;

    float diffuse = max(dot(n, sunDirection), 0.0);
    // Oceans are the bluest parts of the map, so only those reflect the sun.
    float water = clamp((base.b - base.r) * 3.0, 0.0, 1.0);
    float spec = pow(max(dot(n, normalize(sunDirection + v)), 0.0), 40.0) * shine * water;
    float rim = pow(1.0 - max(dot(n, v), 0.0), 3.0) * (0.25 + 0.75 * diffuse);

    vec3 color = base * (0.08 + 1.05 * diffuse) + vec3(spec) + rimColor * rim;
    finalColor = vec4(color, 1.0);
}
