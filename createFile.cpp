#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>

std::string headersLinux = R"(
#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <random>
#include <math.h>
#include <string>
#include <string_view>
#include <algorithm>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

GLFWwindow* window = nullptr;
int width = 800, height = 800;
int bufferWidth, bufferHeight;

void print(auto output, bool endline = true) {
    if (endline == true) {
        std::cout << output << std::endl;
    } else if (endline == false) {
        std::cout << output;
    }
}

auto flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

void Interface() {
    ImGui::Begin("ImGui Window");
    ImGui::Text("Hello World");
    ImGui::End();
}

int main() {
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    if (!glfwInit()) {
        print("Failed To Start GLFW");
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    window = glfwCreateWindow(width, height, "Window", NULL, NULL);
    if (!window) {
        print("Failed To Start Window");
        glfwTerminate();
        return EXIT_FAILURE;
    }
    glfwMakeContextCurrent(window);

    float xscale, yscale;
    glfwGetWindowContentScale(window, &xscale, &yscale);
    float dpiScale = xscale;

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        print("Failed To Start GLEW");
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    ImGui::GetStyle().ScaleAllSizes(dpiScale);

    ImGuiIO& io = ImGui::GetIO();
    float baseFontSize = 16.0f;
    io.Fonts->AddFontFromFileTTF("/usr/share/fonts/google-noto-vf/NotoSans[wght].ttf", baseFontSize * dpiScale); // THIS FONT PATH IS FOR FEDORA. REPLACE WITH YOUR DISTRO'S FONT PATH

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
        glViewport(0, 0, bufferWidth, bufferHeight);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        Interface();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_SUCCESS;
}
)";

std::string headersWindows = R"(
#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <random>
#include <math.h>
#include <string>
#include <string_view>
#include <algorithm>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

GLFWwindow* window = nullptr;
int width = 800, height = 800;
int bufferWidth, bufferHeight;

void print(auto output, bool endline = true) {
    if (endline == true) {
        std::cout << output << std::endl;
    } else if (endline == false) {
        std::cout << output;
    }
}

auto flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

void Interface() {
    ImGui::Begin("ImGui Window");
    ImGui::Text("Hello World");
    ImGui::End();
}

int main() {
    if (!glfwInit()) {
        print("Failed To Start GLFW");
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    window = glfwCreateWindow(width, height, "Window", NULL, NULL);
    if (!window) {
        print("Failed To Start Window");
        glfwTerminate();
        return EXIT_FAILURE;
    }
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        print("Failed To Start GLEW");
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
        glViewport(0, 0, bufferWidth, bufferHeight);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        Interface();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_SUCCESS;
}
)";

std::string headersMac = R"(
#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <random>
#include <math.h>
#include <string>
#include <string_view>
#include <algorithm>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

GLFWwindow* window = nullptr;
int width = 800, height = 800;
int bufferWidth, bufferHeight;

void print(auto output, bool endline = true) {
    if (endline == true) {
        std::cout << output << std::endl;
    } else if (endline == false) {
        std::cout << output;
    }
}

auto flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

void Interface() {
    ImGui::Begin("ImGui Window");
    ImGui::Text("Hello World");
    ImGui::End();
}

int main() {
    if (!glfwInit()) {
        print("Failed To Start GLFW");
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    window = glfwCreateWindow(width, height, "Window", NULL, NULL);
    if (!window) {
        print("Failed To Start Window");
        glfwTerminate();
        return EXIT_FAILURE;
    }
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        print("Failed To Start GLEW");
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
        glViewport(0, 0, bufferWidth, bufferHeight);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        Interface();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_SUCCESS;
}
)";

void createFile(std::string operatingSystem) {
    std::string fileName;
    std::string path;

    std::cout << "Input File Name(MUST end in .cpp) : ";
    std::cin >> fileName;
    std::cout << std::endl;

    if (operatingSystem == "LINUX") {
        std::cout << "Input Path(Example : Documents Or Documents/Projects ) NO SPACES : ";
        std::cin >> path;
        std::cout << std::endl;

        const char* homeDir = getenv("HOME");

        std::string fullPath = std::string(homeDir) + "/" + path + "/" + fileName;

        std::ofstream file(fullPath);
        file << headersLinux << std::endl;
        file.close();
    } else if (operatingSystem == "WINDOWS") {
        const char* user = std::getenv("USERPROFILE");

        std::cout << "Input Path NO SPACES : ";
        std::cin >> path;
        std::cout << std::endl;

        std::string fullPath = std::string(user) + R"(\)" + path + R"(\)" + fileName;

        std::ofstream file(fullPath);
        file << headersWindows << std::endl;
        file.close();
    } else if (operatingSystem == "MACOS") {
        std::cout << "Input Path(no / needed on front or end) NO SPACES : ";
        std::cin >> path;
        std::cout << std::endl;

        const char* homeDir = getenv("HOME");

        std::string fullPath = std::string(homeDir) + "/" + path + "/" + fileName;

        std::ofstream file(fullPath);
        file << headersMac << std::endl;
        file.close();
    }
}

int main() {
    #ifdef _WIN32
        createFile("WINDOWS");
    #elif defined(__linux__)
        createFile("LINUX");
    #elif defined(__APPLE__)
        createFile("MACOS");
    #endif

    return EXIT_SUCCESS;
}