# Intermediate-Game-Programming

[Original Google Doc](https://docs.google.com/document/d/1HkDfM_usZ14yPsnzR0j-6tzNyPpKzzsSt5x_NP5g6ow/edit?usp=sharing)

### Week 1
* Run transformations in OpenGL locally without relying on “crazy setup” to make it easier for the students (Ended up doing this with CMake in Visual Studio)
* Familiarize yourself with and translate the first 2 weeks of lectures
  * [Introduction](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/OpenGL%20Translations/1_Introduction) and [Triangles](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/OpenGL%20Translations/2_Triangles)

### Week 2
* Add remaining libraries to template (glm and Shader files)
* Translate [transformations lecture](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/OpenGL%20Translations/4_Transformations) to new libraries, pretty much word for word

### Week 3
* Translate [Shaders Lecture](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/OpenGL%20Translations/18_Shaders) to new libraries (encapsulates every lecture)
* Translate [SDL3D Lecture](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/OpenGL%20Translations/19_3D) to new libraries

### Week 4
* Research an take [notes](https://github.com/thomasmoledo/Intermediate-Game-Programming/blob/main/Notes/Week4Notes.md) on Component Oriented Programming
  * ["Evolve Your Hierarchy"](https://cowboyprogramming.com/2007/01/05/evolve-your-heirachy/)—Mick West
  * ["Component"](https://gameprogrammingpatterns.com/component.html)—Bob Nystrom, Game Programming Patterns
  * ["Entity Systems are the Future of MMOG Development"](https://t-machine.org/index.php/2007/09/03/entity-systems-are-the-future-of-mmog-development-part-1/)—Adam Martin (Part 1 is enough for now).
  * [EnTT docs—"Crash Course: entity-component system"](https://skypjack.github.io/entt/md_docs_2md_2entity.html) EnTT is a real, production-grade C++ ECS library (used in Minecraft's Bedrock engine, among others).

### Week 5
* Translate [base entity class](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/Raylib%20Projects/EntityClass) from RayLib notes into COP

### Week 6
* Write up how everything in the new component project works
  * Step by step OOP -> COP
  * Define Registry, Component, Entity, Systems
  * How is main.cpp affected
  * iPad Notes [here](https://github.com/thomasmoledo/Intermediate-Game-Programming/blob/main/Notes/Week6iPadNotes.pdf), rest of the notes [here](https://github.com/thomasmoledo/Intermediate-Game-Programming/blob/main/Notes/Week6Notes.md)
* Rewrite systems.cpp (from Week 5 COP Entity Class raylib program)to be more similar to lectures

### Week 8
* Translate [final notes lecture](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/Raylib%20Projects/Finale) to COP
* Find a direction to take this for the course
  * Find the most used components to add (inventory, hitboxes, ai)

### Week 9
* Write an [Intro to Component Oriented Programming Lecture](https://github.com/thomasmoledo/Intermediate-Game-Programming/blob/main/Notes/Lecture/lecture.md)
  * Use Github lectures as template
  * Theory + Entity Class

### Week 10
* Set up [a basic 3D program in Raylib](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/Raylib%20Projects/3D)
  * Stay as close to the systems/coding style from class
  * Make it an easy transition
  * Transform a 3D Object

### Week 11
* Write [a program in raylib to simulate 3D collisions](https://github.com/thomasmoledo/Intermediate-Game-Programming/tree/main/Raylib%20Projects/Collisions)
* Upload everything to GitHub and document it with README.md(s)
