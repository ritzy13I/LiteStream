#pragma once

#include <iostream>
#include <vector>
#include <string_view>

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#include <GLFW/glfw3.h>
#include <glad.h>

namespace lst {
    using string = const char*;

    inline void printf(lst::string text) {
        std::cout << text << "\n";
    }
        
    namespace Window {

        enum WindowFlags : unsigned int {
            LITE_RESIABLE = 0
        };

        unsigned int flags[64] = {};

        inline unsigned int widht = 0;
        inline unsigned int height = 0;
        inline lst::string windowname = nullptr;

        inline GLFWwindow* window = nullptr;
 
        struct Shader {
            unsigned int VBO = 0;
            unsigned int VAO = 0;

            int vertexCount = 0;

            unsigned int ShaderProgram = 0;

            inline void createShader(int r, int g, int b, std::vector<float> vertices) {                 // fest aber halt so einmal sagen ab dann immer GENAU so 

                vertexCount = static_cast<int>(vertices.size() / 3);

                const char* vertexShaderSource = "#version 330 core\n"
                    "layout (location = 0) in vec3 aPos;\n"
                    "void main()\n"
                    "{\n"
                        "gl_Position = vec4(aPos, 1.0);\n"
                    "}\n";

                const char *fragmentShaderSource = "#version 330 core\n"
                    "out vec4 FragColor;\n"
                    "uniform vec4 u_Color;\n"
                    "void main()\n"
                    "{\n"
                    "   FragColor = u_Color;\n"
                    "}\0";
                
                unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
                unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

                glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
                glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);

                glCompileShader(vertexShader);
                glCompileShader(fragmentShader);      

                ShaderProgram = glCreateProgram();

                glAttachShader(ShaderProgram, vertexShader);
                glAttachShader(ShaderProgram, fragmentShader);

                glLinkProgram(ShaderProgram);

                glDeleteShader(vertexShader);
                glDeleteShader(fragmentShader);

                // langweilige komplizierte zeug

                glGenVertexArrays(1, &VAO);
                glGenBuffers(1, &VBO);

                glBindVertexArray(VAO);

                glBindBuffer(GL_ARRAY_BUFFER, VBO);
                glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
                glEnableVertexAttribArray(0);

                glBindBuffer(GL_ARRAY_BUFFER, 0);
                glBindVertexArray(0);

                glUseProgram(ShaderProgram);

                int vertexColorLocation = glGetUniformLocation(ShaderProgram, "u_Color");

                glUniform4f(vertexColorLocation, r/255.0f, g/255.0f, b/255.0f, 1.0f);

            }

            inline void renderShader() {
                glUseProgram(ShaderProgram);
                glBindVertexArray(VAO);
                glDrawArrays(GL_TRIANGLES, 0, vertexCount);
            }

            // !                                 es ist wichtig das der User seinen eigenen Shader schreiben kann oder den "Basic" benutzen kann

            inline void createSmartShader(std::vector<float> vertices) {          // ist komplizierter aver unterstützt bald sachen wie uniform() etc...

                vertexCount = static_cast<int>(vertices.size() / 6);

                const char* vertexShaderSource = "#version 330\n"
                "layout (location = 0) in vec3 aPos;\n"
                "layout (location = 1) in vec3 aColor;\n"
                "out vec3 ourColor;\n"
                "void main() {\n"
                "   gl_Position = vec4(aPos, 1.0f);\n"
                "   ourColor = aColor;\n"
                "}\n";

                const char* fragmentShaderSource = "#version 330\n"
                "out vec4 FragColor;\n"
                "in vec3 ourColor;\n"
                "void main() {\n"
                "   FragColor = vec4(ourColor, 1.0f);\n"
                "}\n";

                unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
                unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

                glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
                glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);

                glCompileShader(vertexShader);
                glCompileShader(fragmentShader);

                ShaderProgram = glCreateProgram();

                glAttachShader(ShaderProgram, vertexShader);
                glAttachShader(ShaderProgram, fragmentShader);

                glLinkProgram(ShaderProgram);

                glDeleteShader(vertexShader);
                glDeleteShader(fragmentShader);

                // LANGWEILIG

                glGenVertexArrays(1, &VAO);
                glGenBuffers(1, &VBO);

                glBindVertexArray(VAO);

                glBindBuffer(GL_ARRAY_BUFFER, VBO);
                glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
                glEnableVertexAttribArray(0);

                glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
                glEnableVertexAttribArray(1);

                glBindBuffer(GL_ARRAY_BUFFER, 0);
                glBindVertexArray(0);
            }

            inline void createMAshader() {                // ist extra für spizielle Shader und sachen wie VBO extra
                //
            }
        };

        inline void liteEnable(WindowFlags flag) {
            if (flag == LITE_RESIABLE) {
                flags[0] = 1;
            }
        }

        inline void framebuffer_size_callback(GLFWwindow* win, int widht, int height) {
            lst::Window::widht = widht;
            lst::Window::height = height;
            glViewport(0, 0, widht, height);
        }

        inline int createWindow(unsigned int Height_, unsigned int Widht_, lst::string name) {
            if (!glfwInit()) {
                printf("cant initialize GLFW");
                return 0;
            }

            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

            glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);

            window = glfwCreateWindow(Widht_, Height_, name, nullptr, nullptr);

            windowname = name;
            height = Height_; widht = Widht_;
            if (window == nullptr) {
                printf("cant create Window");
                glfwTerminate();

                return 0;
            }

            glfwMakeContextCurrent(window);
            glfwSwapInterval(1);

            if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
                printf("cant initialize GLAD");
                glfwDestroyWindow(window);
                window = nullptr;
                glfwTerminate();
                return 0;
            } 

            glEnable(GL_FRAMEBUFFER_SRGB);

            glViewport(0, 0, static_cast<int>(Widht_), static_cast<int>(Height_));

            // muss am ende sein:
            if (flags[0]) {
                glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
            }
            
            return 1;
        }

        inline int WindowShouldClose() {
            return glfwWindowShouldClose(window);
        }

        inline void beginFrame() {
            glfwPollEvents();
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }

        inline void endFrame() {
            glfwSwapBuffers(window);
        }

        inline void clear(const int r, const int g, const int b) {
            glClearColor(r/255.0f, g/255.0f, b/255.0f, 1.0f);
        }
    } 
}