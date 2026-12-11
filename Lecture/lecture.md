<h2 align=center>Tommy's Lecture</h2>

<h1 align=center>Component Oriented Programming!</h1>

<h3 align=center>
<a id="fg-1"></a>

<p align=center>
    <img src="assets/freddycat.jpg">
    </img>
</p>

<p align=center>
    <sub>
        <strong>Figure I</strong>: ur ur ur ur ur
    </sub>
</p>
</h3>

<p align=center><strong><em>Song of the day</strong>: <a href="https://www.youtube.com/watch?v=4vmGSLHk7uQ"><strong><u>Confidence</u></strong></a> by Kim (2009)</em></p>

---

## Sections

1. [**What Is Component Oriented Programming?**](#1)

2. [**Why Switch from OOP**](#2)

3. [**Rewriting our Entity Class**](#3)

	1. [**`Creating our Registry`**](#3-1)

	2. [**`Splitting up our Components`**](#3-2)

	3. [**`Writing our Systems`**](#3-3)

	4. [**`Updating main`**](#3-4) 

---
<a id="1"></a>

## What Is Component Oriented Programming?

Component Oriented Programming, or COP for short, is a sofware paradigm where you builds systems out of independent, interchangeable, and reusable units called components.

<h3 align=center>
<a id="fg-2"></a>

<p align=center>
    <img src="assets/COPvOOP.png">
    </img>
</p>

<p align=center>
    <sub>
        <strong>Figure II</strong>: COP vs. OOP Visual Comparison
    </sub>
</p>
</h3>

### `Component`

Components are the building blocks of this paradigm. These components are our fields split into their smallest possible functionality. Fields that interact with each other explicitly go together in the same components. (i.e. position, scale, and angle being components of a Transform2D component). We will represent these with structs.

### `Entity`

Entities are the simplest of all the aspects, being just an id used to identity what game entity you're refering too, this will be used to look up a specific game object from our registry and access all of it's components. For this implementation they will just be an integer.

### `Registry`

A Registry is a collection of everything in our game and will represent our Entity Component System. We will use this to hold, access, and manage all of our entities and their components. Think of them like our entity arrays and scenes. 

### `System`

Systems make everything work, bringing functionality to our game and where we'll tell our game what to do with each component. For example, a rendering system would take all the relevent components and render our objects on the screen. For our implementation that would be the transform, sprite, animations, and movement components. This essentially replaces our class methods.

<br>

<a id="2"></a>

## Why Switch from OOP?

### Pros

1. Scales much more efficiently
2. Each System/Component is independent

Due to the nature of components being completely independant of one another, adding new components won't cause issues with pre-exisiting components and allow developers to add, update, or remove systems without fear breaking others.

### Cons

1. More complicated inital setup
2. Harder to visualize than OOP
3. Not as intuitive as OOP

<br>

<a id="3"></a>

## Rewriting our Entity Class

To see how these concepts actually apply to our code, were going to rewrite our first entity class from OOP to COP. To do this well follow these steps:

1. Create your registry class (or import an Entity Component System like [**EnTT**](https://github.com/skypjack/entt))
2. Split the entity class's fields into individual components
3. Rewrite your Entity class functionality into individual systems for each of the processes. (Render, Update, Transform, etc.)
4. Update your main.cpp to call the systems instead of the methods of the entity class

<br>

<a id="3-1"></a>

### `1. Creating our Registry`

We need to create a way to keep track of all our entities and their respective components so that's where the registry comes in. The registry is a collection of maps, one for each component. This allows us to access specific components in O(1) time instead of iterating through an array, using the Entity number as the key.

```cpp
// REGISTRY_H
using Entity = std::uint32_t;

template <typename T>
using Store = std::unordered_map<Entity, T>;  // saves us a lot of writing

struct Registry
{
    Entity next = 0;

    // create an unordered map for each component
    Store<Transform2D> transforms;
    Store<Movement>  movements;
    Store<Collider>  colliders;
    Store<Sprite>    sprites;
    Store<Animation> animations;

    // creates a new entity and returns its id
    Entity create() { return next++; }

    // deletes every entity in the registry
    void destroy(Entity e)
    {
        transforms.erase(e);
        movements.erase(e);
        colliders.erase(e);
        sprites.erase(e);
        animations.erase(e);
    }
};
```

In our implementation we have an unordered_map for each component, this allows our systems to iterate through all the entities that have a certain component and giving us an efficient way to access specific entities aswell.

<br>

<a id="3-2"></a>

### `2. Splitting up our Components`

Instead of every field being under the entity class, they’re split up into components by functionality and placed in their own .h file. Since their functionality come from the systems, there is no need for a .cpp.

```cpp
// COMPONENTS_H
struct Transform2D
{
    Vector2 position{ 0.0f, 0.0f };
    Vector2 scale{ 250.0f, 250.0f };
    float   angle = 0.0f;
};

struct Movement
{
    Vector2   direction{ 0.0f, 0.0f };
    int       speed  = 200;
    Direction facing = DOWN;
};

struct Collider
{
    Vector2 dimensions{ 250.0f, 250.0f };
};

struct Sprite
{
    Texture2D   texture{};
    TextureType type = SINGLE;
    Vector2     sheetDimensions{ 0.0f, 0.0f };
};

struct Animation
{
    std::map<Direction, std::vector<int>> atlas;
    int   frameSpeed   = 14;
    int   currentFrame = 0;
    float time         = 0.0f;
};

```

<br>

<a id="3-3"></a>

### `3. Writing our Systems`

Now to the big one, rewriting our functionality. We need to separate each action our game needs to take into seperate systems that we will then call in our main game loop

```cpp
// SYSTEMS_H
void movementSystem(Registry &w, float dt);
void animationSystem(Registry &w, float dt);
void renderSystem(Registry &w);

// Helper Function
bool isColliding(const Registry &w, Entity a, Entity b);
```

Movement system. This is how our player will move. For each entity in the register that has a movement component(in this case just the player), edit its Transform2D component with the values in its movement component. Every entity will have a Transform2D component or else it has no location in the game world but since only our player has a movement component, this will only apply to them!

```cpp
// SYSTEMS_CPP
void movementSystem(Registry &reg, float dt)
{
    for (auto &[e, m] : reg.movements)
    {
        auto iter = reg.transforms.find(e);
        if (iter == reg.transforms.end()) continue;


        iter->second.position.x += m.speed * m.direction.x * dt;
        iter->second.position.y += m.speed * m.direction.y * dt;
    }
}
```

Animation System. Get the sprite and movement components from the registry, determine if the entity should be animated, get the frames for the correct direction, then update the current frame if max fps cap has been reached/passed.

```cpp
void animationSystem(Registry &reg, float dt)
{
    for (auto &[e, anim] : reg.animations)
    {
        // Get the sprite and movement components for this entity
        auto sIter = reg.sprites.find(e);
        auto mIter = reg.movements.find(e);
        if (sIter == reg.sprites.end() || mIter == reg.movements.end()) 
      continue;
        const Sprite &spt = sIter->second;
        const Movement &mov = mIter->second;


        // Only animate if the sprite has an atlas and the entity is 
     moving
        if (spt.type != ATLAS) continue;
        if (GetLength(mov.direction) == 0.0f) continue;


        // Choose the direction
        const auto &frames = anim.atlas.at(mov.facing);
        if (frames.empty()) continue;


        // Update the current frame if enough time has passed
        anim.time += dt;
        if (anim.time >= 1.0f / anim.frameSpeed)
        {
            anim.time = 0.0f;
            anim.currentFrame = (anim.currentFrame + 1) % 
      static_cast<int>(frames.size());
        }
    }
}

```

Render System.

```cpp
void renderSystem(Registry &reg)
{
    for (auto &[e, sprite] : reg.sprites)
    {
        // Get the transform component for this entity
        auto tIter = reg.transforms.find(e);
        if (tIter == reg.transforms.end()) continue;
        const Transform2D &t = tIter->second;
       
        Rectangle src;


        // If sprite has an atlas, get the UV rectangle for the current 
     frame
        if (sprite.type == ATLAS)
        {
            // Get the animation and movement components for this entity
            auto aIter = reg.animations.find(e);
            auto mIter = reg.movements.find(e);
            if (aIter == reg.animations.end() || 
          mIter == reg.movements.end()) continue;
            const Movement &mov = mIter->second;
            const Animation &anim = aIter->second;


            // Get the texture coordinates from the current frame and 
         direction
            int frame = anim.atlas.at(mov.facing)[anim.currentFrame];
            src = getUVRectangle(&sprite.texture, frame,
                                 sprite.sheetDimensions.y, 
                           sprite.sheetDimensions.x);
        }


        // If sprite is a single texture, use the whole texture
        else
        {
            src = { 0.0f, 0.0f,
                    static_cast<float>(sprite.texture.width),
                    static_cast<float>(sprite.texture.height) };
        }


        // Draw the sprite
        Rectangle dst    = { t.position.x, t.position.y, 
                       t.scale.x, t.scale.y };
        Vector2   origin = { t.scale.x / 2.0f, t.scale.y / 2.0f };
        DrawTexturePro(sprite.texture, src, dst, origin, t.angle, WHITE);
    }
}
```

<br>

<a id="3-4"></a>

### `4. Updating main`

Main loop stays the same

```cpp
// MAIN_CPP
int main(void)
{
    initialise();


    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }


    shutdown();
    return 0;
}
```

Process input is the same but instead updates the player's movement component to be used in the movement system.

```cpp
void processInput()
{
    Movement &m = gRegistry.movements.at(gPlayer);
    m.direction = { 0.0f, 0.0f };


    if (IsKeyDown(KEY_A))      { m.direction.x = -1; m.facing = LEFT;  }
    else if (IsKeyDown(KEY_D)) { m.direction.x =  1; m.facing = RIGHT; }
    if (IsKeyDown(KEY_W))      { m.direction.y = -1; m.facing = UP;    }
    else if (IsKeyDown(KEY_S)) { m.direction.y =  1; m.facing = DOWN;  }


    // to avoid faster diagonal speed
    if (GetLength(m.direction) > 1.0f) Normalise(&m.direction);


    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}
```

Update is now a lot shorter since you don’t have to code functionality in it anymore, now only being used to call each system. Order of execution of the systems is important.

```cpp
void update()
{
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;


    movementSystem(gRegistry, deltaTime);
    animationSystem(gRegistry, deltaTime);


    UpdateMusicStream(gBGM);
}
```

Render is similar the same principle as update, now only calling the render system

```cpp
void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));


    renderSystem(gRegistry);


    EndDrawing();
}
```

Shutdown’s only difference is that it loops through the registry to unload and erase everything.

```cpp
void shutdown()
{
    for (auto &[e, s] : gRegistry.sprites) UnloadTexture(s.texture);
    for (Entity e = 0; e < gRegistry.next; ++e) gRegistry.destroy(e);


    UnloadMusicStream(gBGM);
    CloseAudioDevice();
    CloseWindow();
}
```

<br>