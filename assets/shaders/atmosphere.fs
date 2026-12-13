#version 330
// Halo around a planet. Only the far side of a slightly bigger sphere is drawn,
// so the glow is strongest next to the planet and fades out into space.
in vec3 fragNormal;
in vec3 fragPosition;

uniform vec3 sunDirection;
uniform vec3 viewPos;
uniform vec3 rimColor;

out vec4 finalColor;

void main()
{
    vec3 n = normalize(fragNormal);
    vec3 v = normalize(viewPos - fragPosition);
    float depth = clamp(-dot(n, v) / 0.36, 0.0, 1.0);
    float day = clamp(dot(n, sunDirection) + 0.5, 0.05, 1.0);
    finalColor = vec4(rimColor, depth * depth * day);
}
