#version 330 core

in vec2 TexCord;
out vec4 FragColor;

uniform sampler2D aTexture;

void main(){
    FragColor = texture(aTexture, TexCord);
}