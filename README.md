# King Donkey 🦍

> **Important disclaimer:** This repository archives my very first complex programming project! I wrote it during my 1st semester at university to pass the *Basics of Computer Programming* course. 
>
> For this assignment, we were strictly instructed **not to use Object-Oriented Programming (OOP)** as we didn't even cover them at that point. As a result, the entire game is built using pure procedural C++—relying entirely on C-style `structs`, pointers, and global state passing rather than classes. 

## About The Game

"King Donkey" is a 2D platformer heavily inspired by the classic arcade game *Donkey Kong*. Built from the ground up using the **SDL2** library for rendering and input handling, the game features custom physics, animated sprites, and multiple stages. 

Instead of relying on a modern game engine, I manually programmed the core game loop, entity management, and frame-rate-independent movement.



## Features

* **Custom Physics System:** Implements gravity, momentum-based acceleration, jumping mechanics, and terminal velocity.
* **Procedural Collision Detection:** Uses custom mathematical bounds (Axis-Aligned Bounding Boxes) to handle player interactions with solid platforms, climbable ladders, and deadly barrels.

* **Delta-Time Movement:** Calculates the time between frames (`delta`) to ensure the game runs at the exact same speed regardless of the computer's hardware or framerate.
* **Entity Management:** Manages arrays of up to 100 on-screen objects (barrels, platforms, coins) by toggling `.active` state flags within structures.
* **3 Playable Stages:** Hardcoded levels with increasing difficulty, ending with a princess rescue.
* **Score System:** Players earn points by collecting coins, jumping over moving barrels, and completing stages quickly before the time-drain penalty kicks in.

## Controls

* **Arrow Keys:** Move Left / Right
* **Up / Down:** Climb ladders
* **Space:** Jump
* **Numpad 1, 2, 3:** Jump directly to Level 1, 2, or 3
* **Numpad 0:** Load empty debug map
* **N:** Start New Game
* **Esc:** Exit Game

## Technical Structure

Because OOP was restricted, the game's architecture relies on passing centralized data structures (`game_t`, `player_t`, `gametime_t`) by reference into dedicated manager functions. 

The main loop continuously handles:
1. **Clock Tracking:** Calculates FPS and delta time.
2. **Graphics:** Clears the screen and dynamically draws active sprites based on the player's current animation state (Idle, Walk, Jump, Climb).
3. **Input Polling:** Captures keyboard events and updates velocity vectors.
4. **Physics Updates:** Applies gravity to the player and active barrels, then resolves any platform boundaries.
5. **Win/Loss Conditions:** Checks for overlap between the player's coordinates and hostile objects or the level exit.
