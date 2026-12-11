#version 330

in vec3 fragPosition;
in vec3 fragNormal;
in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

uniform vec3 lightPos;
uniform vec3 lightDir;

uniform float innerCutoff;
uniform float outerCutoff;
uniform float lightPower;
uniform float luzambiental;
uniform vec4 colSeleccion;

out vec4 finalColor;

void main()
{
    vec3 normal = normalize(fragNormal);

    // Dirección hacia la luz
    vec3 lightVector = normalize(lightPos - fragPosition);

    // Distancia a la luz
    float distanceToLight = length(lightPos - fragPosition);

    // Intensidad del cono
    float theta = dot(lightVector, normalize(-lightDir));

    float intensity = smoothstep(
        outerCutoff,
        innerCutoff,
        theta
    );

    // Iluminación difusa
    float diffuse = max(dot(normal, lightVector), 0.0);

    // Atenuación
    float attenuation = 1.0 / (
        1.0 + 0.09 * distanceToLight
        + 0.032 * distanceToLight * distanceToLight
    );

    // Textura y color original
    vec4 objectColor = texture(texture0, fragTexCoord)
                     * colDiffuse
                     * fragColor;

    // Iluminación
    vec3 ambient = vec3(0.06, 0.09, 0.18)*luzambiental;
    vec3 luzAzul = vec3(0.65, 0.78, 1.0);

    vec3 lighting = ambient +
                luzAzul * lightPower * diffuse * intensity * attenuation;

    // Color final iluminado
    vec3 color = objectColor.rgb * lighting;

    // Efecto de selección
    color = mix(color, colSeleccion.rgb, colSeleccion.a);

    // Brillo adicional
    color += colSeleccion.rgb * colSeleccion.a * 0.8;

    finalColor = vec4(color, objectColor.a);
}