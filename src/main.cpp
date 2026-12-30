#include <SDL.h>
#include <iostream>
#include <cmath>

// Villkorad OpenGL-laddning för Android vs PC
#ifdef __ANDROID__
    #include <GLES3/gl32.h>
    #include <android/log.h>
    #define LOG_INFO(...) __android_log_print(ANDROID_LOG_INFO, "MittApp", __VA_ARGS__)
    #define LOG_ERR(...)  __android_log_print(ANDROID_LOG_ERROR, "MittApp", __VA_ARGS__)
#else
    #include <glad/glad.h>
    #define LOG_INFO(...) printf(__VA_ARGS__); printf("\n")
    #define LOG_ERR(...)  fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n")
#endif

// Exempel på shader som fungerar på både OpenGL 4.6 (med liten header-växel) och ES 3.2
#ifdef __ANDROID__
    const char* glslVersion = "#version 320 es\nprecision mediump float;\n";
#else
    const char* glslVersion = "#version 460 core\n";
#endif

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        LOG_ERR("Kunde inte initiera SDL2: %s", SDL_GetError());
        return -1;
    }

    // Ställ in OpenGL-profil beroende på plattform
#ifdef __ANDROID__
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
#else
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
#endif

    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    // På Android ignoreras 800x600 och fönstret blir automatiskt fullskärm
    SDL_Window* window = SDL_CreateWindow(
        "SDL2 OpenGL & Android",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );

    if (!window)
    {
        LOG_ERR("Kunde inte skapa SDL-fönster: %s", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_GLContext glContext = SDL_GL_CreateContext(window);
    if (!glContext)
    {
        LOG_ERR("Kunde inte skapa OpenGL-kontext: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // Ladda GLAD endast på PC
#ifndef __ANDROID__
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        LOG_ERR("Kunde inte initiera GLAD");
        return -1;
    }
#endif

    LOG_INFO("OpenGL Version: %s", glGetString(GL_VERSION));

    // Variabler för swipe-detektering (normaliserade koordinater 0.0 -> 1.0)
    float touchStartX = 0.0f;
    float touchStartY = 0.0f;
    const float SWIPE_THRESHOLD = 0.12f; // Minst 12% av skärmen för att räknas som swipe

    float bgR = 0.1f, bgG = 0.2f, bgB = 0.3f;
    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                {
                    running = false;
                }
            }
            // Touch-start (Android)
            else if (event.type == SDL_FINGERDOWN)
            {
                touchStartX = event.tfinger.x;
                touchStartY = event.tfinger.y;
            }
            // Touch-slut -> Räkna ut swipe (Android)
            else if (event.type == SDL_FINGERUP)
            {
                float dx = event.tfinger.x - touchStartX;
                float dy = event.tfinger.y - touchStartY;

                if (std::abs(dx) > std::abs(dy) && std::abs(dx) > SWIPE_THRESHOLD)
                {
                    if (dx > 0)
                    {
                        LOG_INFO("Swipe HÖGER!");
                        bgR = 0.6f; bgG = 0.2f; bgB = 0.2f; // Röd nyans
                    }
                    else
                    {
                        LOG_INFO("Swipe VÄNSTER!");
                        bgR = 0.2f; bgG = 0.6f; bgB = 0.2f; // Grön nyans
                    }
                }
                else if (std::abs(dy) > std::abs(dx) && std::abs(dy) > SWIPE_THRESHOLD)
                {
                    if (dy > 0)
                    {
                        LOG_INFO("Swipe NER!");
                        bgR = 0.2f; bgG = 0.2f; bgB = 0.6f; // Blå nyans
                    }
                    else
                    {
                        LOG_INFO("Swipe UPP!");
                        bgR = 0.6f; bgG = 0.6f; bgB = 0.2f; // Gul nyans
                    }
                }
            }
        }

        // Uppdatera viewport om fönstret ändrar storlek eller mobilen roteras
        int width, height;
        SDL_GL_GetDrawableSize(window, &width, &height);
        glViewport(0, 0, width, height);

        glClearColor(bgR, bgG, bgB, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DeleteContext(glContext);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
