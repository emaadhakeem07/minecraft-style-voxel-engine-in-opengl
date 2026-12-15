#ifndef h_bc
#define h_bc

#include "glad.h"
#include <stdlib.h>

void createVertexArrayBuffer(unsigned int *VAO, unsigned int *VBO, unsigned int *EBO, float* vertices, int* indices, int rt) {
    // printf("%f", vertices[1]);
    float vertices1[20]; 
    for (int i = 0 ;i < 20;i++) {
        vertices1[i] = *(vertices+i);
    }
    int indices1[6]; 
    for (int j = 0;j < 6;j++) {
        indices1[j] = *(indices+j); 
    }

    glGenVertexArrays(1, VAO); 
    glGenBuffers(1, VBO); 
    glBindVertexArray(*VAO);
    glBindBuffer(GL_ARRAY_BUFFER, *VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices1), vertices1, GL_STATIC_DRAW);
    glGenBuffers(1, EBO); 
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *EBO); 
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices1), indices1, GL_STATIC_DRAW);

    if (rt == 0) {
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)(3*sizeof(float)));
        glEnableVertexAttribArray(1); 
    }else if ( rt == 1) {
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
    }
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}

#endif