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
out vec4 finalColor;

void main()
{
    vec3 normal = normalize(fragNormal);

    // Direccion desde el objeto hacia la luz
    vec3 lightVector = normalize(lightPos - fragPosition);

    // Distancia a la luz
    float distanceToLight = length(lightPos - fragPosition);

    // Calculamos el angulo del cono
    float theta = dot(lightVector, normalize(-lightDir));

    float intensity = smoothstep(
        outerCutoff,
        innerCutoff,
        theta
    );

    // Iluminacion difusa
    float diffuse = max(dot(normal, lightVector), 0.0);

    // Atenuacion por distancia
    float attenuation = 1.0 / (
        1.0 + 0.09 * distanceToLight
        + 0.032 * distanceToLight * distanceToLight
    );

    // Color del objeto
    vec4 objectColor = texture(texture0, fragTexCoord)
                    * colDiffuse
                    * fragColor;

    // Luz ambiental + spotlight
    vec3 ambient = vec3(0.5);
    vec3 lighting = ambient +
                    lightPower * diffuse * intensity * attenuation;

    finalColor = vec4(objectColor.rgb * lighting, objectColor.a);
}