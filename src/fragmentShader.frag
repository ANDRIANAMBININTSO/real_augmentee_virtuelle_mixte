#version 330 core
in vec3 normal;
//uniform vec3 wallColor;
//uniform vec3 lightDir;     // direction d'où vient la lumière
out vec4 FragColor;

void main()
{
    // produit scalaire : 1 si la face regarde la lumière, 0 si elle est de côté
    //float lum = max(dot(normalize(normal), normalize(lightDir)), 0.0);
    //FragColor = vec4(wallColor * lum, 1.0);
    FragColor = vec4(1.0, 0.5, 0.2, 1.0);
}