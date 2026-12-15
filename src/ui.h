#ifndef H_UI
#define H_UI

#include "bc.h"
#include "shader.h"

float vertices_ui[] = {
    -1.0f,  1.0f, 0.0f,
     1.0f,  1.0f, 0.0f, 
     1.0f, -1.0f, 0.0f, 
    -1.0f, -1.0f, 0.0f
};

int indices_ui[] = {
    0, 1, 2,
    2, 3, 0
};

unsigned int uivao, uivbo, uiebo; 
void ui_setup() {
    createVertexArrayBuffer(&uivao, &uivbo, &uiebo, vertices_ui, indices_ui, 1);
}

void render_ui(Shader ui_shader, float hbw) {
    glUseProgram(ui_shader.ID);
    glUniform1f(glGetUniformLocation(ui_shader.ID, "hbw"), hbw); 
    glBindVertexArray(uivao); 
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0); 
}

void end_ui() {
    glDeleteVertexArrays(1, &uivao); 
    glDeleteBuffers(1, &uivbo); 
    glDeleteBuffers(1, &uiebo);
}

#endif
