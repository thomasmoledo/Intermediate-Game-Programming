1. The problem. Why does the course's current Entity class get worse as it grows? Use a
concrete example from the raylib course or your OpenGL translation—an actual class that's
carrying fields it doesn't need, or a virtual function that only three of your ten entity types
ever override.

* Super heavy base classes that need to support all of the derived classes even if something is used by only one of them
* Constant refactoring as game grows
* As you add new things you need to go back and edit the base classes to support it, which often introduces bugs to other already existing derived classes / parts of the game
* Adding one thing often means changing a lot of other stuff to support it and not interfere
* Not as readable for someone who isn’t already familiar with the code structure
* Basically OOP with a flipped hierarchy

Intro to Game Programming Project 4
```cpp
void Entity::update(
    float   deltaTime,
    Entity *player,
    Map    *map,
    Entity *collidableEntities,
    int     collisionCheckCount
)
{
    if (mEntityStatus == INACTIVE) return;


    if (mEntityType == NPC) AIActivate(player, deltaTime);


    resetColliderFlags();


    mVelocity.x = mMovement.x * mSpeed;


    mVelocity.x += mAcceleration.x * deltaTime;
    mVelocity.y += mAcceleration.y * deltaTime;


    // ––––– JUMPING ––––– //
    if (mIsJumping)
    {
        // STEP 1: Immediately return the flag to its original false state
        mIsJumping = false;


        // STEP 2: The player now acquires an upward velocity
        mVelocity.y -= mJumpingPower;
    }


    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(collidableEntities, collisionCheckCount);
    checkCollisionY(map);


    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(collidableEntities, collisionCheckCount);
    checkCollisionX(map);
   
    if (mTextureType == ATLAS)
    {
        if (mEntityType == NPC && (mAIType == LERPER || mAIType == FLYER || mAIType == CHARGER))
            animate(deltaTime);


        else if (mEntityType == PLAYER && (GetLength(mMovement) != 0 && mIsCollidingBottom &&
                (mDirection == LEFT || mDirection == RIGHT || mDirection == UP || mDirection == DOWN)))
            animate(deltaTime);


        else if (mEntityType == PLAYER && (mDirection == IDLE_LEFT || mDirection == IDLE_RIGHT))
            animate(deltaTime);
    }
}
```
This needs to work with both AI and player, which then leads to us having 3 different if blocks to just to call animate(deltaTime)...
```cpp
enum Direction    { LEFT, UP, RIGHT, DOWN, IDLE_RIGHT, IDLE_LEFT, JUMP_RIGHT, JUMP_LEFT, FALL_RIGHT, FALL_LEFT };
enum EntityStatus { ACTIVE, INACTIVE                   };
enum EntityType   { PLAYER, BLOCK, PLATFORM, NPC, NONE };
enum AIType       { WANDERER, FOLLOWER, LERPER, FLYER, CHARGER };
enum AIState      { WALKING, IDLE, FOLLOWING           };
```
Player does not need 8 different AIType/States but are required due to the class being for but the enemy and player

2. What "component," "entity," and "system" mean, precisely. Not a dictionary definition—I
want to know how EnTT (and, if you looked at a second library, how it) actually represents
each of those three things internally. An entity in EnTT is not a class instance; what is it, concretely?

**Entity.** An entity is just an integer. entt::entity is an enum class over a std::uint32_t by default, and a 64-bit variant is available. The integer is split into two bit fields by entt_traits: the low 20 bits are the entity number (an index), and the high 12 bits are a version. In the 64-bit configuration it’s 32 and 32. It has no members and no vtable, and it doesn’t own or point to anything. It is only a key.

The registry tracks entities in a sparse-set-like structure. Destroying an entity bumps its version and recycles the number through a free list. That means a stale handle (right number, old version) fails registry.valid(e) rather than silently aliasing the new occupant. (The exact layout of the entity storage and free list has been reworked across 3.x releases, but the number/version split and recycling behavior are stable.)

**Component.** A component is any C++ type: a struct, a primitive, or an empty tag. There is no base class or registration. The first time you use type T, the registry creates a storage<T>, which it keeps in a map from T’s type id to a type-erased pool pointer.

storage<T> derives from a sparse_set and has three parts:
* A sparse array, paged and indexed by entity number. Each slot holds the position of that entity’s data in the packed arrays, or a null marker.
* A packed array of entities, dense, which is what you iterate.
* A packed array of T payloads, parallel to the entity array, stored in fixed-size pages (component_traits<T>::page_size, default 1024 elements). Empty types get no payload array, so tags cost only the entity bookkeeping.

So registry.get<T>(e) means: find the pool for T, use e’s number to find its page in the sparse array, read the index, then read payload[index]. Removal swaps the last element into the hole to keep the packed arrays dense. With in_place_delete = true, it leaves a tombstone instead, which keeps pointers stable but leaves holes.

**System.** EnTT has no system abstraction. A system is whatever code you write that iterates the pools, usually a function or lambda over a view or group:
* A view is non-owning. It picks the smallest of the requested pools to iterate and tests the others with contains. It has no state of its own and doesn’t reorder anything.
* An owning group actively rearranges the packed arrays of its pools so that the entities having all the grouped components sit as a contiguous prefix. Iteration is then a straight linear walk over parallel arrays, at the cost that a pool can be owned by only one group at a time.

EnTT does ship optional helpers (scheduler/process, organizer, signals like on_construct), but they’re utilities rather than a system concept built into the ECS.

flecs, for contrast

flecs makes different choices on all three:

* **Entity:** a 64-bit id, with a 32-bit index and a 32-bit generation. Components, tags, and relationship pairs are entities too (a component is an entity with a Component marker), so the id space is shared. A per-entity record points to its current table and row.
* **Component:** data is stored by **archetype**. Each unique set of component ids gets a table with one column (a dense array) per component, so adding or removing a component moves the entity’s data between tables. EnTT instead stores each component type in its own pool, so adding a component never moves the others.
* **System:** a first-class entity wrapping a cached query plus a callback, scheduled by a pipeline according to phases and dependencies.

**General Definitions not in terms of the EnTT library** 

**Entity**

An entity represents a general-purpose object. In a game engine context, for example, every coarse game object is represented as an entity. Usually, it only consists of a unique ID. Implementations typically use a plain integer for this.

**Component**

A component characterizes an entity as possessing a particular aspect, and (the component) holds the data needed to model that aspect. For example, every game object that can take damage might have a Health component associated with its entity. Implementations typically use structs, classes, or associative arrays.

**System**

A system is a process that acts on all entities with the desired components. For example, a physics system may query for entities having mass, velocity and position components, iterate over the results, and do physics calculations for each entity using the set of components.
