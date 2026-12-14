# Architecture

## Technologies
- C++17 or higher for the server and client.
- SDL3 for rendering and input handling on the client.
- SDLGPU (or SDL 2D renderer) for GPU accelerated rendering on the client.

## World
- Using a procedural generation with a seed.
- Dvided into chunks. Size TBD (Depends on tile size).
- Static world, only the seed is communicated to the client. The client generates the world locally.

## Client
- The client is responsible for rendering the world and handling user input.
- The client receives the seed from the server and generates the world locally using the same procedural generation algorithm.
- The client handles collision detection and physics simulation for the player character.
- The client communicates with the server to send player actions and receive updates about the game state.
- The client interpolates the game state received from the server to provide a smooth experience for the player.

## Server
- The server is responsible for managing the game state and handling player actions.
- The server receives player actions from the client and updates the game state accordingly.
- The server sends updates about the game state to the client in its area, including information about other players.
- The server may also handle additional game logic, such as spawning enemies or managing game events.
- The server checks for cheating by validating player actions and ensuring that they are consistent with the game rules.
- The main server loop runs at a fixed tick rate. Client facing threads validate and process incoming messages from clients, while the main server thread updates the game state and sends updates to clients.
- The server puts projectile references in chunks that are relevant to the projectile's position. The server sends updates about projectiles to clients in the relevant chunks.

## Server synchronization
- For synchronization of game state, 2 copies will be used. One for the main thread to update and one for the client facing threads to read from and write to. An atomic operation will update the index of the copy that is being used by the main thread. This allows for a lock-free approach to synchronizing game state between threads.
- For projectiles, a ring buffer is used to store a maximum amount of new projectiles.

## Game state
- The game state includes information about the players and projectiles in the game world.
- The server maintains the authoritative game state and sends updates to the clients as needed.

## Communication
- Using TCP protocol for reliable communication between the client and server.
- Use of event system to handle communication between the client and server. (PlayerMovedEvent, PlayerShotEvent, etc.)