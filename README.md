# 🏰 Tower Defense Game (C++ / SFML)

## Overview

This project implements a simplified Tower Defense game in C++, using SFML for graphics and input handling.
The main objective is to defend a limited resource (treasure / lives) against waves of creatures that dynamically navigate the map using shortest-path planning (A*).

### The project emphasizes:

* Practical C++ programming
* Data structures and algorithms
* Real-time game logic
* Dynamic pathfinding under changing environments

## Game Objective

Creatures continuously spawn, enter the map through tunnels, and attempt to reach the treasure.
The player must strategically place towers using limited resources—to damage or stop them.

### Key gameplay rules:

* Each creature reaching the treasure steals one life and then attempts to escape
* Towers consume materials and act as dynamic obstacles
* If all paths are blocked, creatures must still reach the treasure (fallback logic)
* Game ends when all lives are lost

## Functional Features

* Grid-based navigation using A* shortest-path algorithm
* Dynamic obstacle handling (towers alter paths in real time)
* State-based creature behavior (seeking → escaping)
* Three tower types with different cost, range, and damage
* Economy system with material rewards from defeated creatures
* Real-time combat with health bars and visual feedback
* SFML-based UI (map, sidebar, resources, game over screen)

## Core Technical Concepts

<img width="1700" height="500" alt="image" src="https://github.com/user-attachments/assets/bd6e8b8f-d4d7-47bf-8145-74908f2592df" />

### Pathfinding (A*)

* Grid-based A* algorithm
* 4-directional movement (no diagonal clipping)
* Dynamic re-planning when towers are placed
* Special bypass mode when all paths are blocked

### Creature (State-Based)

* Seeking state: move toward treasure
* Escaping state: after stealing treasure, return to exit
* Visual state change when carrying treasure
* Health tracking and removal upon death

### Tower System

| Tower Type | Cost   | Range  | Damage | Purpose           |
|-----------|--------|--------|--------|-------------------|
| Wood      | Low    | Medium | Low    | Early defense     |
| Stone     | Medium | Large  | Medium | Area control      |
| Gold      | High   | Medium | High   | Late-game power   |

### Additional rules:

* Towers can only be placed on grass tiles
* Towers cannot shoot creatures inside tunnels
* Placement updates the navigation grid immediately

## Map & World Design

* Grid-based map (up to 25×25)
* Separate entry tunnel, main board, and exit tunnel
* Accurate grid ↔ pixel coordinate mapping

### Strict tile-type logic:
* Walkable tiles
* Blocked tiles (towers)
* Special tunnel tiles

## Project Structure
****************image************
~~
├── main.cpp          # Game controller & main loop
├── Map.h / Map.cpp   # Grid, tiles, and rendering
├── Creature.h/.cpp   # Enemy logic, states, movement
├── Tower.h/.cpp      # Tower properties and attacks
├── Pathfinder.h/.cpp# A* pathfinding implementation
├── Tile.h            # Tile structure and types
├── assets/           # Textures, fonts
~~

## Testing & Validation
The game was validated using structured functional test cases, including:
* Creature navigation & treasure stealing
* Tower placement rules & material deduction
* Dynamic path recalculation
* Fully blocked path handling
* Combat, health reduction, and rewards
* Game-over condition
All test cases passed successfully.

## Final Results
The final version includes:
* Fully playable tower defense loop
* Real-time pathfinding with dynamic obstacles
* Balanced economy and progression
* Clear visual feedback (health bars, firing lines)
* Game over screen and UI indicators

## Key Learnings
* Practical implementation of A* in dynamic environments
* Managing real-time updates efficiently
* Importance of strict coordinate consistency (grid vs pixels)
* Debugging complex interactions between logic and rendering
* Designing fallback logic to prevent deadlocks in gameplay

## Future Improvements

* Additional creature types and waves
* Tower upgrades and special abilities
* Sound effects and animations
* Smarter enemy AI behaviors
* Performance optimizations for large maps

## License
This project was developed for academic purposes as part of the VIBOT Master’s program.
