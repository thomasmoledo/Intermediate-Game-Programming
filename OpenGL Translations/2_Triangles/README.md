Triangles Lecture Changes

Line 17
```cpp
#ifdef _WINDOWS
#include <GL/glew.h>
#endif

#include <SDL.h>
#include <SDL_opengl.h>
#include "glm/mat4x4.hpp"                // 4x4 Matrix
#include "glm/gtc/matrix_transform.hpp"  // Matrix transformation methods
#include "ShaderProgram.h"               // We'll talk about these later in the course
```
to
```cpp
#include "ShaderProgram.h"               // We'll talk about these later in the course
#include "glm/gtc/matrix_transform.hpp"  // Matrix transformation methods
```
+all Introduction Lecture Changes
