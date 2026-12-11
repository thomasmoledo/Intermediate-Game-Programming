Transformations Lecture Changes

Line 1
```cpp
#define GL_SILENCE_DEPRECATION
#define GL_GLEXT_PROTOTYPES 1
#define LOG(argument) std::cout << argument << '\n'

#ifdef _WINDOWS
#include <GL/glew.h>
#endif

#include <SDL.h>
#include <SDL_opengl.h>
#include "glm/mat4x4.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "ShaderProgram.h"
```
to
```cpp
#define GL_SILENCE_DEPRECATION
#define GL_GLEXT_PROTOTYPES 1
#define LOG(argument) std::cout << argument << '\n'


#include "ShaderProgram.h"               // We'll talk about these later in the course
#include "glm/gtc/matrix_transform.hpp"  // Matrix transformation methods
```

+all Introduction Lecture Changes
