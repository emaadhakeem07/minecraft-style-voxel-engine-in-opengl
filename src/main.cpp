#define STB_IMAGE_IMPLEMENTATION

#include "lights.h"
#include "textures.h"
#include "finder.h"

#include "terrain.h"
#include "ui.h"
#include <GLFW/glfw3.h>

#include <stdio.h> 
#include <string.h>
#include "shader.h"
#include "fish.h"
#include <random>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
static void curosr_pos_callback(GLFWwindow* window, double xpos, double ypos); 

void processInput(GLFWwindow* window); 
void createVertexArrayBuffer(unsigned int *VAO, unsigned int *VBO, unsigned int *EBO, float* vertices, int* indices);

const int nlights = 10; 
light lights_arr[nlights];

// settings
unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;
float hbw = ((float)SCR_HEIGHT/(float)SCR_WIDTH); 
double delta_time = 0; 
double prev_xpos = 0, prev_ypos = 0, vel_xpos = 0, vel_ypos = 0; 
double cursor_move_time = 0; 

int main () {
    std::cout << "enter a seed for your world: "; 
    int seed; 
    std::cin >> seed; 

    createWorld(seed);

    memset(lights_arr, 0, sizeof(light));
    lights_arr[0].x = 0.0f; 
    lights_arr[0].y = 0.0f; 
    lights_arr[0].z = -2.0f; 

    lights_arr[0].r = 1.0f; 
    lights_arr[0].g = 1.0f; 
    lights_arr[0].b = 1.0f; 
    lights_arr[0].a = 1.0f; 

    float camera_pos[3] = {0, 20, 0}; 
    float camera_angle[3] = {0, 0, 0};

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        printf("Failed to create GLFW window"); 
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, curosr_pos_callback);
    // glfwSetJoystickCallback(joystick_callback); 
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); 

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Failed to initialize GLAD"); 
        return -1;
    }
    
    unsigned int VAO_up, VAO_down, VAO_0, VAO_90, VAO_180, VAO_270, VBO_up, VBO_down, VBO_0, VBO_90, VBO_180, VBO_270, EBO; 
    unsigned int e_vao, e_vbo, e_ebo; 

    float quad_vertices[] = {
        -1.0f,  1.0f, 0.0f, 0.0f, // t l
         1.0f,  1.0f, 1.0f, 0.0f, // t r
        -1.0f, -1.0f, 0.0f, 1.0f, // b l
         1.0f, -1.0f, 1.0f, 1.0f  // b r
    };

    float square_up_v[] = {
        -0.5f, 0.5f, -0.5f,  0.5f, 0.5f, // t l
         0.5f, 0.5f, -0.5f,  0.5f, 1.0f, // t r
        -0.5f, 0.5f,  0.5f,  1.0f, 0.5f, // b l
         0.5f, 0.5f,  0.5f,  1.0f, 1.0f  // b r
    };

    float square_side_v_0[] = {
        -0.5f,  0.5f,  0.5f, 0.5f, 0.0f, // t l
         0.5f,  0.5f,  0.5f, 1.0f, 0.0f, // t r
        -0.5f, -0.5f,  0.5f, 0.5f, 0.5f, // b l
         0.5f, -0.5f,  0.5f, 1.0f, 0.5f  // b r
    };

    float square_side_v_90[] = {
        0.5f,  0.5f, -0.5f,  0.5f, 0.0f, // t l
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // t r
        0.5f, -0.5f, -0.5f,  0.5f, 0.5f, // b l
        0.5f, -0.5f,  0.5f,  1.0f, 0.5f  // b r
    };
    
    float square_side_v_180[] = {
         0.5f,  0.5f, -0.5f, 0.5f, 0.0f, // t l
        -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, // t r
         0.5f, -0.5f, -0.5f, 0.5f, 0.5f, // b l
        -0.5f, -0.5f, -0.5f, 1.0f, 0.5f  // b r
    };

    float square_side_v_270[] = {
        -0.5f,  0.5f,  0.5f, 0.5f, 0.0f, // t l
        -0.5f,  0.5f, -0.5f, 1.0f, 0.0f, // t r
        -0.5f, -0.5f,  0.5f, 0.5f, 0.5f, // b l
        -0.5f, -0.5f, -0.5f, 1.0f, 0.5f  // b r
    };

    float square_down_v[] = {
        -0.5f, -0.5f, -0.5f, 0.0f, 0.5f, // t l
         0.5f, -0.5f, -0.5f, 0.0f, 1.0f, // t r
        -0.5f, -0.5f,  0.5f, 0.5f, 0.5f, // b l
         0.5f, -0.5f,  0.5f, 0.5f, 1.0f  // b r
    };

    int square_up_i[] = {
        0, 1, 2, 
        2, 3, 1
    };

    glGenVertexArrays(1, &e_vao); 
    glGenBuffers(1, &e_vbo); 
    glBindVertexArray(e_vao);
    glBindBuffer(GL_ARRAY_BUFFER, e_vbo); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vertices), quad_vertices, GL_STATIC_DRAW);
    glGenBuffers(1, &e_ebo); 
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, e_ebo); 
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(square_up_i), square_up_i, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2*sizeof(float)));
    glEnableVertexAttribArray(1); 
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);

    createVertexArrayBuffer(&VAO_up, &VBO_up, &EBO, square_up_v, square_up_i, 0);
    createVertexArrayBuffer(&VAO_down, &VBO_down, &EBO, square_down_v, square_up_i, 0);
    createVertexArrayBuffer(&VAO_0, &VBO_0, &EBO, square_side_v_0, square_up_i, 0);
    createVertexArrayBuffer(&VAO_90, &VBO_90, &EBO, square_side_v_90, square_up_i, 0);
    createVertexArrayBuffer(&VAO_180, &VBO_180, &EBO, square_side_v_180, square_up_i, 0);
    createVertexArrayBuffer(&VAO_270, &VBO_270, &EBO, square_side_v_270, square_up_i, 0);

    ui_setup(); 
    fish_setup(); 

    Shader shader_program_1("../src/vertexshader1.glsl", "../src/fragmentshader1.glsl");
    Shader ui_shader_program("../src/vertexshader_ui.glsl", "../src/fragmentshader_ui.glsl");
    Shader fish_shader_program("../src/vertex_shader_fish.glsl", "../src/fragment_shader_fish.glsl");
    Shader shader_program_2("../src/vertex_shader_2.glsl", "../src/fragment_shader_2.glsl");

    unsigned int texture1, texture_wood, texture_leaves, texture_fire; 
    createTexture(&texture1, shader_program_1.ID, "texture1", 0, "./grass.png");
    createTexture(&texture_wood, shader_program_1.ID, "texture_wood", 1, "./wood.png");
    createTexture(&texture_leaves, shader_program_1.ID, "texture_leaves", 2, "./leaves.png");
    createTexture(&texture_fire, shader_program_1.ID, "texture_fire", 3, "./fire.png");

    // frame buffer exp1   
    unsigned int framebuffer;
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);    

    unsigned int textureColorbuffer;
    glGenTextures(1, &textureColorbuffer);
    glBindTexture(GL_TEXTURE_2D, textureColorbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureColorbuffer, 0);  

    unsigned int rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo); 
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, SCR_WIDTH, SCR_HEIGHT);  
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {    
        printf("ERROR::FRAMEBUFFER:: Framebuffer is not complete!\n"); 
    }
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer); 
    // 

    float x_rad, y_rad, z_rad; 
    x_rad = y_rad = z_rad = 0; 

    int pressed = 0;
    double t1 = 0, t2 = 0; 
    
	float fov = 90.0f; 

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS, 4, 0xFF);
    glStencilOpSeparate(GL_FRONT_AND_BACK, GL_KEEP, GL_KEEP, GL_REPLACE);
    glStencilMask(0xFF); 

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  

    glEnable(GL_BLEND);  
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); 

    float mov_speed = 9.0f; 
    int fpressed = 0, pressed2 = 0, pressed3 = 0;
    enum BLOCKS pBlock = GRASS; 
    enum STATUS sStatus = NORMAL; 

    // GLFWgamepadstate state; 
    
    while (!glfwWindowShouldClose(window)) 
    {

        // int count; 
        // const unsigned char* buttons = glfwGetJoystickButtons(GLFW_JOYSTICK_1, &count); 
        // printf("%c\n", buttons[0]); 

        seed += float(glfwGetTime());


        if (glfwGetKey(window, GLFW_KEY_1)) {
            pBlock = GRASS; 
            sStatus = NORMAL; 
        }
        if (glfwGetKey(window, GLFW_KEY_2)) {
            pBlock = WOOD; 
            sStatus = NORMAL; 
        }
        if (glfwGetKey(window, GLFW_KEY_3)) {
            pBlock = LEAVES; 
            sStatus = NORMAL; 
        }
        if (glfwGetKey(window, GLFW_KEY_4)) {
            sStatus = ON_FIRE; 
            pBlock = AIR; 
        }
        if (glfwGetKey(window, GLFW_KEY_5)) {
            pBlock = GLASS; 
            sStatus = NORMAL; 
        }
        if (glfwGetKey(window, GLFW_KEY_6)) {
            pBlock = WATER; 
            sStatus = NORMAL; 
        }

        t2 = glfwGetTime(); 
        delta_time = t2 - t1; 
        t1 = t2; 

        // printf("fps: %lf\n", 1.0f/delta_time);

        // int present = glfwJoystickPresent(GLFW_JOYSTICK_1); 
        // const float* axes;
        // const unsigned char *buttons;
        // // if (present) {
        //     int count;
        //     axes = glfwGetJoystickAxes(GLFW_JOYSTICK_1, &axescount);
            // printf("%f\n", axes[0]);

            // int buttoncount; 
            // buttons = glfwGetJoystickButtons(GLFW_JOYSTICK_1, &buttoncount);
            // for (int i = 0; i < buttoncount; i++) {
            //     if (buttons[i] == GLFW_PRESS) {
            //         printf("%d\n", i);
            //     }
            // }
        // }

        seed += floor(t2); 

        if (glfwGetKey(window, GLFW_KEY_X)) x_rad+= 0.8f*delta_time; 
        if (glfwGetKey(window, GLFW_KEY_Y)) y_rad+= 0.8f*delta_time; 
		if (glfwGetKey(window, GLFW_KEY_Z)) z_rad+= 0.8f*delta_time; 
        if (glfwGetKey(window, GLFW_KEY_A)) {
            camera_pos[0] -= mov_speed * delta_time * sin(camera_angle[1] + 3.1415/2); 
            camera_pos[2] -= mov_speed * delta_time * cos(camera_angle[1] + 3.1415/2);
        }
        if (glfwGetKey(window, GLFW_KEY_D)) {
            camera_pos[0] -= mov_speed * delta_time * sin(camera_angle[1] - 3.1415/2); 
            camera_pos[2] -= mov_speed * delta_time * cos(camera_angle[1] - 3.1415/2);
        }
        if (glfwGetKey(window, GLFW_KEY_S)) {
            camera_pos[2] -= mov_speed * delta_time * cos(camera_angle[1]); 
            camera_pos[0] -= mov_speed * delta_time * sin(camera_angle[1]);
        }
        if (glfwGetKey(window, GLFW_KEY_W)) {
            camera_pos[2] += mov_speed * delta_time * cos(camera_angle[1]); 
            camera_pos[0] += mov_speed * delta_time * sin(camera_angle[1]); 
        }
        if (glfwGetKey(window, GLFW_KEY_Q)) 
            camera_pos[1] += mov_speed * delta_time; 
        if (glfwGetKey(window, GLFW_KEY_E)) 
            camera_pos[1] -= mov_speed * delta_time; 

        // movement
        if (t2 - cursor_move_time < 0.01) {
            if ((camera_angle[0] > -3.1415f/2.0f && vel_ypos < 0) || (camera_angle[0] < 3.1415f/2.0f && vel_ypos > 0)) {
                camera_angle[0] += 0.003f * vel_ypos * delta_time ; 
            }
            camera_angle[1] += 0.003f * vel_xpos * delta_time; 
        }

        //fov
		if (glfwGetKey(window, GLFW_KEY_L)) fov += 10.0f * delta_time; 
		if (glfwGetKey(window, GLFW_KEY_K)) fov -= 10.0f * delta_time; 
        
        float x_rad_mat[] = {
            1, 0, 0, 0,
            0, cos(x_rad), -sin(x_rad), 0, 
            0, sin(x_rad),  cos(x_rad), 0,
            0, 0, 0, 1
        };

        float y_rad_mat[] = {
            cos(y_rad), 0, sin(y_rad), 0, 
            0, 1, 0, 0, 
            -sin(y_rad), 0, cos(y_rad), 0, 
            0, 0, 0, 1
        };

        float z_rad_mat[] = {
            cos(z_rad), -sin(z_rad), 0, 0, 
            sin(z_rad), cos(z_rad), 0, 0, 
            0, 0, 1, 0, 
            0, 0, 0, 1
        };
        
        
        float x_rad_cam[] = {
            1, 0, 0, 0,
            0, cos(camera_angle[0]), -sin(camera_angle[0]), 0, 
            0, sin(camera_angle[0]),  cos(camera_angle[0]), 0,
            0, 0, 0, 1
        };
        float y_rad_cam[] = {
            cos(camera_angle[1]),  0, sin(camera_angle[1]), 0, 
            0, 1, 0, 0, 
            -sin(camera_angle[1]), 0, cos(camera_angle[1]), 0, 
            0, 0, 0, 1
        };
        float z_rad_cam[] = {
            cos(camera_angle[2]), -sin(camera_angle[2]), 0, 0, 
            sin(camera_angle[2]),  cos(camera_angle[2]), 0, 0, 
            0, 0, 1, 0, 
            0, 0, 0, 1
        };
        
        if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS && !pressed) 
        {
            pressed = 1;
            int *data = (int*) malloc(sizeof(int)); 
            glGetIntegerv(GL_POLYGON_MODE, data);
            if (*data == GL_FILL) 
            {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); 
            }
            else 
            {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); 
            }
            free(data); 
        }
        else if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_RELEASE && pressed) 
        {
            pressed = 0; 
        }
        
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer); 
        glEnable(GL_DEPTH_TEST);

        processInput(window);
        glClearColor(0.7f, 0.7f, 0.9f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
        
        glUseProgram(shader_program_1.ID); 
        glUniform1f(glGetUniformLocation(shader_program_1.ID, "hbw"), hbw);
		glUniformMatrix4fv(glGetUniformLocation(shader_program_1.ID, "mat_rot_x"), 1, GL_FALSE, x_rad_mat);
        glUniformMatrix4fv(glGetUniformLocation(shader_program_1.ID, "mat_rot_y"), 1, GL_FALSE, y_rad_mat);
        glUniformMatrix4fv(glGetUniformLocation(shader_program_1.ID, "mat_rot_z"), 1, GL_FALSE, z_rad_mat);
		glUniform1f(glGetUniformLocation(shader_program_1.ID, "fov"), fov); 
		glUniformMatrix4fv(glGetUniformLocation(shader_program_1.ID, "mat_rot_x_cam"), 1, GL_FALSE, x_rad_cam);
        glUniformMatrix4fv(glGetUniformLocation(shader_program_1.ID, "mat_rot_y_cam"), 1, GL_FALSE, y_rad_cam);
        glUniformMatrix4fv(glGetUniformLocation(shader_program_1.ID, "mat_rot_z_cam"), 1, GL_FALSE, z_rad_cam);

        glUniform1f(glGetUniformLocation(shader_program_1.ID, "stage"), 0);
        glUniform1f(glGetUniformLocation(shader_program_1.ID, "gTime"), t1); 

        glUseProgram(fish_shader_program.ID); 
        glUniform1f(glGetUniformLocation(fish_shader_program.ID, "hbw"), hbw);
        glUniformMatrix4fv(glGetUniformLocation(fish_shader_program.ID, "mat_rot_x"), 1, GL_FALSE, x_rad_mat);
        glUniformMatrix4fv(glGetUniformLocation(fish_shader_program.ID, "mat_rot_y"), 1, GL_FALSE, y_rad_mat);
        glUniformMatrix4fv(glGetUniformLocation(fish_shader_program.ID, "mat_rot_z"), 1, GL_FALSE, z_rad_mat);
        glUniform1f(glGetUniformLocation(fish_shader_program.ID, "fov"), fov); 
        glUniformMatrix4fv(glGetUniformLocation(fish_shader_program.ID, "mat_rot_x_cam"), 1, GL_FALSE, x_rad_cam);
        glUniformMatrix4fv(glGetUniformLocation(fish_shader_program.ID, "mat_rot_y_cam"), 1, GL_FALSE, y_rad_cam);
        glUniformMatrix4fv(glGetUniformLocation(fish_shader_program.ID, "mat_rot_z_cam"), 1, GL_FALSE, z_rad_cam);

        create_shadow_map(shader_program_1); 

        int ls = 0; 
        for (int l = 0; l < 1;l++) {
            ls++; 
            char vname[17]  = "lightPosition[";
            char vname2[15] = "lightColour["; 
            char ll = '0' + l;
            vname[14] = ll;
            vname[15] = ']';
            vname[16] = '\0'; 

            vname2[12] = ll;
            vname2[13] = ']';
            vname2[14] = '\0'; 

            glUniform3f(glGetUniformLocation(shader_program_1.ID, vname), lights_arr[l].x, lights_arr[l].y, lights_arr[l].z); 
            glUniform3f(glGetUniformLocation(shader_program_1.ID, vname2), lights_arr[l].r, lights_arr[l].g, lights_arr[l].b);
        }
        glUniform1i(glGetUniformLocation(shader_program_1.ID, "nLights"), ls); 

        glUniform1f(glGetUniformLocation(shader_program_1.ID, "stage"), 1);

        // face 0: 90 1: 270 2: up 3: down 4: 0 5: 180

        // if (glfwGetKey(window, GLFW_KEY_F) && pressed3 == 0) {
        //     pressed3 = 1; 
        //     find_coord(camera_angle[1], camera_angle[0], camera_pos[0], camera_pos[1], camera_pos[2]); 
        // }else if (!glfwGetKey(window, GLFW_KEY_F)) {
        //     pressed3 = 0;
        // }

        updateChunkCoords(camera_pos[0], camera_pos[1], camera_pos[2]);

        updateTerrain(seed);

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && pressed2 == 0) {

            pressed2 = 1; 

            int select_x, select_y, select_z, face, kxchunk, kychunk; 
            int cxchunk, chunk; 
            bool foundq = find_coord(camera_angle[1], -camera_angle[0], camera_pos[0], camera_pos[1], camera_pos[2], &select_x, &select_y, &select_z, &face, &kxchunk, &kychunk); 

            if (sStatus != NORMAL) {
                if (foundq) {
                    aChunk[kxchunk>=0][kychunk>=0][abs(kxchunk)][abs(kychunk)].blocks_[select_x][select_y][select_z].status = sStatus; 
                }
            }else {
                block blk = {pBlock, sStatus, 0}; 
                if (blk.t == WATER) {
                    blk.water_height = 4; 
                }
                if (foundq){
                    if (face == -2) {
                        set_block(kxchunk, kychunk, select_x+1, select_y, select_z, blk);
                    }else if (face == 2) {
                        set_block(kxchunk, kychunk, select_x-1, select_y, select_z, blk);
                    }else if (face == -3) {
                        set_block(kxchunk, kychunk, select_x, select_y+1, select_z, blk); 
                    }else if (face == 3) {
                        set_block(kxchunk, kychunk, select_x, select_y-1, select_z, blk); 
                    }else if (face == -1) {
                        set_block(kxchunk, kychunk, select_x, select_y, select_z+1, blk); 
                    }else if (face == 1) {
                        set_block(kxchunk, kychunk, select_x, select_y, select_z-1, blk);
                    }
                }
            }
        }

        if (!glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) && !glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT)) {
            pressed2 = 0; 
        }

        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS && pressed2 == 0){
            pressed2 = 1; 
            int select_x, select_y, select_z, facec, kxchunk, kychunk;
            bool foundq = find_coord(camera_angle[1], -camera_angle[0], camera_pos[0], camera_pos[1], camera_pos[2], &select_x, &select_y, &select_z, &facec, &kxchunk, &kychunk); 

            if (foundq && aChunk[kxchunk>=0][kychunk>=0][abs(kxchunk)][abs(kychunk)].blocks_[select_x][select_y][select_z].t != AIR) {
                aChunk[kxchunk>=0][kychunk>=0][abs(kxchunk)][abs(kychunk)].blocks_[select_x][select_y][select_z].t = AIR;
            }
        }

        glClearColor(0.7f, 0.7f, 0.9f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE1); 
        glBindTexture(GL_TEXTURE_2D, texture_wood); 
        glActiveTexture(GL_TEXTURE0); 
        glBindTexture(GL_TEXTURE_2D, texture1); 
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, texture_leaves);
        glActiveTexture(GL_TEXTURE3); 
        glBindTexture(GL_TEXTURE_2D, texture_fire); 

        // printf("hel\n"); 
        ///          0  1  2  3  4
        // rendering c, l, r, u, d;

        renderChunk(xchunk, ychunk, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 

        renderChunk(xchunk-1, ychunk, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 
        renderChunk(xchunk+1, ychunk, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 
        renderChunk(xchunk, ychunk+1, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 
        renderChunk(xchunk, ychunk-1, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 

        renderChunk(xchunk-1, ychunk-1, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 
        renderChunk(xchunk+1, ychunk+1, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 
        renderChunk(xchunk-1, ychunk+1, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 
        renderChunk(xchunk+1, ychunk-1, camera_pos[0],  camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1); 

        renderGlass(camera_pos[0], camera_pos[1], camera_pos[2], VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down, shader_program_1);

        render_fish(fish_shader_program, hbw, 13, 10, 0, camera_pos[0], camera_pos[1], camera_pos[2]);

        render_ui(ui_shader_program, hbw); 

        glBindFramebuffer(GL_FRAMEBUFFER, 0); 
        glUseProgram(shader_program_2.ID); 
        glUniform1f(glGetUniformLocation(shader_program_2.ID, "hbw"), hbw);

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT); 
        glDisable(GL_DEPTH_TEST); 

        glActiveTexture(GL_TEXTURE0); 
        glBindTexture(GL_TEXTURE_2D, textureColorbuffer); 
        glBindVertexArray(e_vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents(); 
    }

    glDeleteVertexArrays(1, &e_vao);
    glDeleteVertexArrays(1, &VAO_up);
    glDeleteVertexArrays(1, &VAO_down);
    glDeleteVertexArrays(1, &VAO_0);
    glDeleteVertexArrays(1, &VAO_90);
    glDeleteVertexArrays(1, &VAO_180);
    glDeleteVertexArrays(1, &VAO_270);
    
    glDeleteBuffers(1, &e_vbo); 
    glDeleteBuffers(1, &VBO_up);
    glDeleteBuffers(1, &VBO_down);
    glDeleteBuffers(1, &VBO_0);
    glDeleteBuffers(1, &VBO_90);
    glDeleteBuffers(1, &VBO_180);
    glDeleteBuffers(1, &VBO_270);
    
    glDeleteBuffers(1, &EBO);
    end_ui(); 
    end_fish();

    free_memory();
    
    glfwTerminate(); 

    return 0; 
}

static void curosr_pos_callback(GLFWwindow* window, double xpos, double ypos) {
    // printf("%lf , %lf \n", vel_xpos, vel_ypos);
    cursor_move_time = float(glfwGetTime());

    vel_xpos = (xpos - prev_xpos)/delta_time;
    vel_ypos = (ypos - prev_ypos)/delta_time; 
    prev_xpos = xpos; 
    prev_ypos = ypos; 
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS || (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) && glfwGetKey(window, GLFW_KEY_W)))
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) 
{
    SCR_HEIGHT = height; 
    SCR_WIDTH = width; 
    hbw = (float)SCR_HEIGHT/(float)SCR_WIDTH; 
    // printf("%f\n", (float)SCR_HEIGHT/(float)SCR_WIDTH);
    glViewport(0, 0, width, height);
}
