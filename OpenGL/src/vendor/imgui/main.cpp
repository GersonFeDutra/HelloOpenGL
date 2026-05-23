#include <cstdio>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

static void glfw_error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

//#define USE_IMGUI_DEMO_WINDOWS 0
#ifdef USE_IMGUI_DEMO_WINDOWS
int main()
{
    glfwSetErrorCallback(glfw_error_callback);

    if (!glfwInit())
        return 1;

    // OpenGL version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        1280,
        800,
        "Dear ImGui + OpenGL",
        nullptr,
        nullptr
    );

    if (!window)
    {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // Initialize GLEW
    if (glewInit() != GLEW_OK)
    {
        fprintf(stderr, "Failed to initialize GLEW\n");
        return 1;
    }

    printf("OpenGL Version: %s\n", glGetString(GL_VERSION));

    // Setup Dear ImGui
    IMGUI_CHECKVERSION();

    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGui::StyleColorsDark();

    // GLSL version
    const char* glsl_version = "#version 330";

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // State
    bool show_demo_window = true;
    bool show_another_window = false;

    ImVec4 clear_color = ImVec4(
        0.45f,
        0.55f,
        0.60f,
        1.00f
    );

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Demo window
        if (show_demo_window)
            ImGui::ShowDemoWindow(&show_demo_window);

        // Main window
        {
            static float f = 0.0f;
            static int counter = 0;

            ImGui::Begin("Hello, world!");

            ImGui::Text("This is some useful text.");

            ImGui::Checkbox(
                "Demo Window",
                &show_demo_window
            );

            ImGui::Checkbox(
                "Another Window",
                &show_another_window
            );

            ImGui::SliderFloat(
                "float",
                &f,
                0.0f,
                1.0f
            );

            ImGui::ColorEdit3(
                "clear color",
                (float*)&clear_color
            );

            if (ImGui::Button("Button"))
                counter++;

            ImGui::SameLine();

            ImGui::Text(
                "counter = %d",
                counter
            );

            ImGui::Text(
                "Application average %.3f ms/frame (%.1f FPS)",
                1000.0f / io.Framerate,
                io.Framerate
            );

            ImGui::End();
        }

        // Another window
        if (show_another_window)
        {
            ImGui::Begin(
                "Another Window",
                &show_another_window
            );

            ImGui::Text(
                "Hello from another window!"
            );

            if (ImGui::Button("Close Me"))
                show_another_window = false;

            ImGui::End();
        }

        // Rendering
        ImGui::Render();

        int display_w;
        int display_h;

        glfwGetFramebufferSize(
            window,
            &display_w,
            &display_h
        );

        glViewport(
            0,
            0,
            display_w,
            display_h
        );

        glClearColor(
            clear_color.x,
            clear_color.y,
            clear_color.z,
            clear_color.w
        );

        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData()
        );

        glfwSwapBuffers(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();

    glfwDestroyWindow(window);

    glfwTerminate();

    return 0;
}
#endif USE_IMGUI_DEMO_WINDOWS
