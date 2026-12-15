#ifndef H_TEXTURES
#define H_TEXTURES

#include "stb_image.h"
#include <iostream>
#include "glad.h"

void createTexture(unsigned int* texture1, unsigned int shaderProgramID, const char* v_name, int index, const char* filepath) {
	glGenTextures(1, texture1);
    glBindTexture(GL_TEXTURE_2D, *texture1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(filepath, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        FILE* f = fopen("textures.txt", "w");
        fprintf(f, filepath);
        for (int i = 0;data[i] < 10;i++) {
            fprintf(f,"texturedata: %c\n", data[i]); 
        }
        fclose(f); 
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    
    stbi_image_free(data);

    glUseProgram(shaderProgramID);
    glBindTexture(GL_TEXTURE_2D, *texture1);
    glUniform1i(glGetUniformLocation(shaderProgramID, v_name), index);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0); 
}

#endif