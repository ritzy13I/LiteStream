#pragma once

#include <iostream>
#include <vector>
#include <string_view>
#include <fstream>
#include <sstream>
#include <chrono>

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#endif

#include <GLFW/glfw3.h>
#include <glad.h>
#include "../../../include/stb_image.h"


namespace lst {
    using string = const char*;

    inline void printf(lst::string text) {
        std::cout << text << "\n";
    }

    inline std::string loadFile(const char* filename) {
        std::ifstream file(filename);

        if (!file.is_open()) {
            std::cout << "cant open the file: " << filename << std::endl;
            return "";
        }

        std::stringstream puffer;
        puffer << file.rdbuf();
        return puffer.str();
    }
        
    namespace Window {

        enum WindowFlags : unsigned int {
            LITE_RESIABLE = 0,
            LITE_LINIAR_COLOR = 1,
            LITE_MAXIMALE_HERTZ = 2,
            LITE_FPS_TITLE = 3
        };

        inline unsigned int flags[64] = {};

        inline unsigned int widht = 0;
        inline unsigned int height = 0;
        inline lst::string windowname = nullptr;

        inline GLFWwindow* window = nullptr;

        inline std::string WindowName;

        inline int Wait = 0;
        inline float FPS_TITEL_WAIT_TIME = 0.75f;

        struct texture {
            unsigned int ID;
            int height = 0;
            int widht = 0;
            int nrChannels = 0;

            inline int load(lst::string path) { // this will load the texture
                stbi_set_flip_vertically_on_load(true);
                unsigned char* data = stbi_load(path, &widht, &height, &nrChannels, 4);
                if (!data) {
                    std::cout << "Textur Fehler: " << path << " -> Grund: " << stbi_failure_reason() << "\n";
                    return false;
                }


                GLenum format = GL_RGBA;

                glGenTextures(1, &ID);
                glBindTexture(GL_TEXTURE_2D, ID);

                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

                glTexImage2D(GL_TEXTURE_2D, 0, format, widht, height, 0, format, GL_UNSIGNED_BYTE, data);
                glGenerateMipmap(GL_TEXTURE_2D);

                stbi_image_free(data);
                glBindTexture(GL_TEXTURE_2D, 0);
                return true;
            }

            inline void bind(unsigned int slot = 0) const {
                glActiveTexture(GL_TEXTURE0 + slot);
                glBindTexture(GL_TEXTURE_2D, ID);
            }
        };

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

            inline void createMAshader(lst::string nameVertex, lst::string nameFrag, std::vector<float> vertices, std::vector<unsigned int> sizes) {                // ist extra für spizielle Shader und sachen wie VBO extra
                std::string vertexShaderSourc_e = loadFile(nameVertex);
                std::string fragmentShaderSourc_e = loadFile(nameFrag);

                const char* vertexShaderSource = vertexShaderSourc_e.c_str();
                const char* fragmentShaderSource = fragmentShaderSourc_e.c_str();

                unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
                unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

                glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
                glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);

                glCompileShader(vertexShader);
                glCompileShader(fragmentShader);

                int success;
                char infoLog[512];
                glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
                if (!success) {
                    glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
                    std::cout << "VERTEX SHADER FEHLER:\n" << infoLog << "\n";
                }

                glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
                if (!success) {
                    glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
                    std::cout << "FRAGMENT SHADER FEHLER:\n" << infoLog << "\n";
                }

                // Und direkt nach glLinkProgram(ShaderProgram); :
                glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &success);
                if (!success) {
                    glGetProgramInfoLog(ShaderProgram, 512, nullptr, infoLog);
                    std::cout << "SHADER LINK FEHLER:\n" << infoLog << "\n";
                }

                ShaderProgram = glCreateProgram();

                glAttachShader(ShaderProgram, vertexShader);
                glAttachShader(ShaderProgram, fragmentShader);

                glLinkProgram(ShaderProgram);
                glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &success);

                glDeleteShader(vertexShader);
                glDeleteShader(fragmentShader);

                // langweilig af

                glGenVertexArrays(1, &VAO);
                glGenBuffers(1, &VBO);

                glBindVertexArray(VAO);

                glBindBuffer(GL_ARRAY_BUFFER, VBO);
                glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

                unsigned int totalFloats = 0;
                for (unsigned int s : sizes) {
                    totalFloats += s;
                }
                vertexCount = static_cast<int>(vertices.size() / totalFloats);

                size_t offsetFloats = 0;
                for (size_t i = 0; i < sizes.size(); ++i) {
                    glVertexAttribPointer(static_cast<GLuint>(i), sizes[i], GL_FLOAT, GL_FALSE, totalFloats * sizeof(float), (void*)(offsetFloats * sizeof(float)));
                    glEnableVertexAttribArray(static_cast<GLuint>(i));

                    offsetFloats += sizes[i];

                }



                glBindBuffer(GL_ARRAY_BUFFER, 0);
                glBindVertexArray(0);
            }

            inline void setShaderValue1a(const char* ValueName, float value) {
                glUseProgram(ShaderProgram);
                int loc = glGetUniformLocation(ShaderProgram, ValueName);
                glUniform1f(loc, value);
            }

            inline void setShaderValue2a(const char* ValueName, float value1, float value2) {
                glUseProgram(ShaderProgram);
                int loc = glGetUniformLocation(ShaderProgram, ValueName);
                glUniform2f(loc, value1, value2);
            }

            inline void setShaderValue2v(const char* ValueName, const std::vector<float>& values) {
                glUseProgram(ShaderProgram);
                int loc = glGetUniformLocation(ShaderProgram, ValueName);
                glUniform2fv(loc, 1, values.data());
            }

            inline void setShaderValue3a(const char* ValueName, float value1, float value2, float value3) {
                glUseProgram(ShaderProgram);
                int loc = glGetUniformLocation(ShaderProgram, ValueName);
                glUniform3f(loc, value1, value2, value3);
            }

            inline void setShaderValue3v(const char* ValueName, std::vector<float> values) {
                glUseProgram(ShaderProgram);
                int loc = glGetUniformLocation(ShaderProgram, ValueName);
                glUniform3fv(loc, 1, values.data());
            }
        };
        inline float getFPS(float dt) {
            return (dt > 0.0f) ? (1.0f / dt) : 0.0f;
        }

        inline void Update(float dt) {
            static float time;
            time += dt;
            if (time > FPS_TITEL_WAIT_TIME) {
                if (flags[2]) {
                    std::string title = WindowName + " - FPS: " + std::to_string(static_cast<int>(getFPS(dt)));
                    glfwSetWindowTitle(window, title.c_str());
                }

                time = 0.0f;
            }
            
        }

        inline int isKeyPressed(int key) {
            return glfwGetKey(window, key) == GLFW_PRESS;
        }

        inline float getDeltaTime() {
            static auto last = std::chrono::steady_clock::now();
            auto now = std::chrono::steady_clock::now();
            float dt = std::chrono::duration<float>(now - last).count();
            last = now;
            return dt;
        }

        inline void liteEnable(WindowFlags flag) {          // LITE_FPS_TITLE is not finished.
            if (flag == LITE_RESIABLE) {
                flags[0] = 1;
            }
            if (flag == LITE_LINIAR_COLOR) {
                flags[1] = 1;
            }
            if (flag == LITE_MAXIMALE_HERTZ) {
                Wait = 1;
            }
            if (flag == LITE_FPS_TITLE) {
                flags[2] = 1;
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

            WindowName = name;

            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

            if (!flags[1]) {
                glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);
            }

            window = glfwCreateWindow(Widht_, Height_, name, nullptr, nullptr);

            windowname = name;
            height = Height_; widht = Widht_;
            if (window == nullptr) {
                printf("cant create Window");
                glfwTerminate();

                return 0;
            }

            glfwMakeContextCurrent(window);
            glfwSwapInterval(Wait);

            if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
                printf("cant initialize GLAD");
                glfwDestroyWindow(window);
                window = nullptr;
                glfwTerminate();
                return 0;
            } 

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            if (!flags[1]) {
                glEnable(GL_FRAMEBUFFER_SRGB);
            }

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