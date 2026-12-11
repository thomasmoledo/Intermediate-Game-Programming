Introduction Lecture Changes

Line 9
```cpp
#include <iostream>
#include <SDL.h>
#include <SDL_opengl.h>

#define GL_SILENCE_DEPRECATION
#define GL_GLEXT_PROTOTYPES 1

#ifdef _WINDOWS
#include <GL/glew.h>
#endif
```
to
```cpp
#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <iostream>

#define GL_SILENCE_DEPRECATION
#define GL_GLEXT_PROTOTYPES 1
```

Line 44
```cpp
g_display_window = SDL_CreateWindow("Hello, World!",
                   SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                   WINDOW_WIDTH, WINDOW_HEIGHT,
                   SDL_WINDOW_OPENGL);
```
to
```cpp
g_display_window = SDL_CreateWindow("Hello, World!",
        WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);
```

Line 61
```cpp
    SDL_GL_MakeCurrent(g_display_window, context);
   
#ifdef _WINDOWS
    glewInit();
#endif
   
    glClearColor(BG_RED, BG_GREEN, BG_BLUE, BG_OPACITY);
```
to
```cpp
    SDL_GL_MakeCurrent(g_display_window, context);
    gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);
```

Line 84
```cpp
if (event.type == SDL_QUIT || event.type == SDL_WINDOWEVENT_CLOSE)
            {
                g_game_is_running = false;
            }
```
to
```cpp
if (event.type == SDL_EVENT_QUIT || 
    event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
            {
                g_game_is_running = false;
            }
```
