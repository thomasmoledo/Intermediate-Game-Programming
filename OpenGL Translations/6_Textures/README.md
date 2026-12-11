Textures Lecture Changes

Line 6
```cpp
#ifdef _WINDOWS
#include <GL/glew.h>
#endif

#include <SDL.h>
#include <SDL_opengl.h>
#include "glm/mat4x4.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "ShaderProgram.h"
#include "stb_image.h"
```
to
```cpp
#include "ShaderProgram.h"
#include "glm/gtc/matrix_transform.hpp"
#include "stb_image.h"
```

Line 35
```cpp
constexpr char KIMI_SPRITE_FILEPATH[]    = "kimi.png",
               TOTSUKO_SPRITE_FILEPATH[] = "totsuko.png";
```
to
```cpp
constexpr char KIMI_SPRITE_FILEPATH[] = "images/kimi.png",
TOTSUKO_SPRITE_FILEPATH[] = "images/totsuko.png";
```

+all Introduction Lecture Changes
