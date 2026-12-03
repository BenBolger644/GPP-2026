# Game FSM Starter Kit

## Overview

This starter kit provides a basic framework for creating a game using C and a finite state machine (FSM) pattern. The project includes essential components such as a `GameObject` class, FSM logic for both `Player` and `NPC` entities, and a simple structure for managing events and states. This kit is designed to help you FSM in game development by focusing on core concepts like event handling, state transitions, and game object management.

The project is organised into several source and header files, along with a `Makefile` to easily compile, build, and run the game.

## Project Structure

```
project-root/
├── bin/                # Directory to hold the compiled binaries (output)
├── include/            # Header files for the project
│   ├── events.h        # Defines event types for the FSM
│   ├── fsm.h           # Defines the FSM logic and state management
│   ├── gameobject.h    # Defines the GameObject structure and functions
│   ├── npc.h           # Defines NPC-specific logic and behaviors
│   └── player.h        # Defines Player-specific logic and behaviors
├── src/                # Source files for the project
│   ├── main.c          # Entry point for the game, sets up and runs the FSM
│   ├── fsm.c           # Contains the FSM logic for handling states and events
│   ├── gameobject.c    # Implements the GameObject functions
│   ├── npc.c           # Implements NPC-specific behaviors
│   └── player.c        # Implements Player-specific behaviors
├── Makefile            # Makefile to build and run the project
└── README.md           # This readme file
```

### Description of Files and Directories

- **`bin/`**: This directory holds the output binary (`fsm_example.bin`), which is the compiled executable of the game.
- **`include/`**: Contains all the header files that define the structures, functions, and interfaces for the game components.
- **`src/`**: Contains the source code for the game logic, including the main game loop, FSM implementation, and entity-specific logic (Player and NPC).
- **`Makefile`**: The Makefile defines the build process, compiles the source files, places the resulting binary in the `bin/` directory, and automatically runs the game after a successful build.

## Key Components

### 1. **Events (`events.h`)**
Defines different types of events that can trigger state changes in the game. Events include:
- `EVENT_MOVE`
- `EVENT_ATTACK`
- `EVENT_DEFEND`
- `EVENT_DIE`

### 2. **Finite State Machine (`fsm.h` & `fsm.c`)**
The FSM manages the state transitions of game objects like the `Player` and `NPC`. The main states are:
- `STATE_IDLE`
- `STATE_WALKING`
- `STATE_ATTACKING`
- `STATE_SHIELD`
- `STATE_DEAD`

The FSM handles event-driven state transitions and ensures each game object behaves according to its current state.

[![](https://mermaid.ink/img/pako:eNqdkttKAzEQhl8lzKV0b7zMhRDMqItrKm5oQSMldNMDdJOyTQQpfXdTa_dQdSvmKvPPN4cfZgtTVxigsPHaG77U80qXydulsiS-l4tXkiRXJJdM4iTlGR70Jm6lxyy7T8UtoQRHKOTkYTjq4Md8t2GNi6E4gzMp2XVnxEFpVzXMH8ecmMjvUsx4TXO8QcHb_Bfwv-4cWat3esZvH_2Tzz7-29p98GfuF4dPmD-ysVB2XwADKE1V6mURL2i7VxT4hSmNAhq_hZnpsPIKlN1FVAfv8nc7BeqrYAZQuTBfAJ3p1SZGYV00F1ira22fnTvGuw_5zcE_?type=png)](https://mermaid.live/edit#pako:eNqdkttKAzEQhl8lzKV0b7zMhRDMqItrKm5oQSMldNMDdJOyTQQpfXdTa_dQdSvmKvPPN4cfZgtTVxigsPHaG77U80qXydulsiS-l4tXkiRXJJdM4iTlGR70Jm6lxyy7T8UtoQRHKOTkYTjq4Md8t2GNi6E4gzMp2XVnxEFpVzXMH8ecmMjvUsx4TXO8QcHb_Bfwv-4cWat3esZvH_2Tzz7-29p98GfuF4dPmD-ysVB2XwADKE1V6mURL2i7VxT4hSmNAhq_hZnpsPIKlN1FVAfv8nc7BeqrYAZQuTBfAJ3p1SZGYV00F1ira22fnTvGuw_5zcE_)




### 3. **Game Objects (`gameobject.h` & `gameobject.c`)**
A `GameObject` represents an entity in the game. It has:
- A name
- A health value
- A state (current and previous states)

Functions to initialize and delete `GameObject` instances are included, along with logic to handle state transitions.

Class diagram

[![](https://mermaid.ink/img/pako:eNqtVfFr4jAU_ldCYOBuTrhfyxDExk3mqqxug7seI9Znm9EmkqZuMvzfL23qjEbx7rj-oHnf-5J-X95L84ljMQfs4TijReEzmkiaRxzp5-ICEV7mhYnqPCIr4Ap9Gqh6bm5Ac7rdHXJFnkkwfQ3GAXHAh_GzC_am017_3oF9MiCB78JDd4VHEk56L4GD98dPwdSgm4jbPkJFFZzxEU57U_I69EfEAV96o_thcOvgxsqxTHg3JCPfgX3Sc8FjsnUxbmkO49kbxKqNgkm_jSifo0lG1yCNK9gr1Y5u-7wKlWQ8QVxn99BqP5YSVkyURR052biUUlf_aLIv-IIlP3-hYhcVFonprkmBZiq1wJVgczTkTO2ktipdl4ccHzJQYLEcxp3eiwzq7myZHoXq1-bNhMhQn3LCFchadMv44vBeD1xySnkC56j1-5-Wcw0b6uXpjjMb8wf1qD0MSh4rJrjt7nDjvzjallyfzBp9pyd_MGdlXUwOH6bch6XcJfqi3Io6MKxbdM9oNY8miYSi0K-0EhWx6gL9f7z8TXIQPrSsphazt79sgwOBzdGxNS4yQVXVwznj1MFzugc28yt1Znhavcn_PwP6a_AIGa1qV6Rs2ZSn2sjr66598j3EeAqSqYbSaD7DslIR_h7hmq9Hnc43Hdid7KGUFpaqiRSxLjAaZOLdWavT6TYXiKc_NTURiqMsc9o8VNZta9mrknvCS72EvWtIie3ayDowje9_mY7bOAeZUzbXt2TdLBFWKejjij09nMOClpmKcMQ3mkpLJcI1j7GnZAltLEWZpNhb0KzQkfHT3LJf6JLyH0Js481v4D9IsQ?type=png)](https://mermaid.live/edit#pako:eNqtVfFr4jAU_ldCYOBuTrhfyxDExk3mqqxug7seI9Znm9EmkqZuMvzfL23qjEbx7rj-oHnf-5J-X95L84ljMQfs4TijReEzmkiaRxzp5-ICEV7mhYnqPCIr4Ap9Gqh6bm5Ac7rdHXJFnkkwfQ3GAXHAh_GzC_am017_3oF9MiCB78JDd4VHEk56L4GD98dPwdSgm4jbPkJFFZzxEU57U_I69EfEAV96o_thcOvgxsqxTHg3JCPfgX3Sc8FjsnUxbmkO49kbxKqNgkm_jSifo0lG1yCNK9gr1Y5u-7wKlWQ8QVxn99BqP5YSVkyURR052biUUlf_aLIv-IIlP3-hYhcVFonprkmBZiq1wJVgczTkTO2ktipdl4ccHzJQYLEcxp3eiwzq7myZHoXq1-bNhMhQn3LCFchadMv44vBeD1xySnkC56j1-5-Wcw0b6uXpjjMb8wf1qD0MSh4rJrjt7nDjvzjallyfzBp9pyd_MGdlXUwOH6bch6XcJfqi3Io6MKxbdM9oNY8miYSi0K-0EhWx6gL9f7z8TXIQPrSsphazt79sgwOBzdGxNS4yQVXVwznj1MFzugc28yt1Znhavcn_PwP6a_AIGa1qV6Rs2ZSn2sjr66598j3EeAqSqYbSaD7DslIR_h7hmq9Hnc43Hdid7KGUFpaqiRSxLjAaZOLdWavT6TYXiKc_NTURiqMsc9o8VNZta9mrknvCS72EvWtIie3ayDowje9_mY7bOAeZUzbXt2TdLBFWKejjij09nMOClpmKcMQ3mkpLJcI1j7GnZAltLEWZpNhb0KzQkfHT3LJf6JLyH0Js481v4D9IsQ)

### 4. **Player and NPC Entities (`player.h`, `npc.h`, `player.c`, `npc.c`)**
These files define specific behavior for `Player` and `NPC` entities:
- The `Player` has attributes like stamina and mana, and behaviors like attacking and shielding.
- The `NPC` has aggression and can perform similar actions like the player.

Both entities use the same FSM system, but each has unique logic for how to handle events in various states.



```c

obj->stateConfigs = (StateConfig *)malloc(sizeof(StateConfig) * STATE_COUNT);

// STATE_IDLE state configuration
State idleValidTransitions[] = {STATE_WALKING, STATE_SHIELD, STATE_DEAD};

obj->stateConfigs[STATE_IDLE].name = "Player_Idle";
obj->stateConfigs[STATE_IDLE].HandleEvent = PlayerIdleHandleEvent;
obj->stateConfigs[STATE_IDLE].Entry = PlayerEnterIdle;
obj->stateConfigs[STATE_IDLE].Update = PlayerUpdateIdle;
obj->stateConfigs[STATE_IDLE].Exit = PlayerExitIdle;
```

```c
// Handles events specific to the Player_Idle state, such as reacting to input
// or conditions that could trigger a state transition (e.g., movement or attack).
void PlayerIdleHandleEvent(Player* obj, Event event);

// Executed when the player enters the idle state. This function can be used to
// reset animations, stop movement, or prepare the player for an idle stance.
void PlayerEnterIdle(Player* obj);

// Called on every update tick while the player remains in the idle state.
// It may handle idle animations or monitor for any transitions to other states.
void PlayerUpdateIdle(Player* obj);

// Executed when the player exits the idle state, allowing cleanup tasks
// or transitions to be set up for the next state (e.g., resetting certain flags).
void PlayerExitIdle(Player* obj);
```

### 5. **Makefile**
The Makefile compiles the source code in the `src/` directory, links the object files, and produces an executable (`fsm_example.bin`) in the `bin/` directory. The build process includes the following steps:
1. **Compiling**: All `.c` files in the `src/` directory are compiled.
2. **Linking**: Object files are linked into the `fsm_example.bin` binary.
3. **Running**: After building the binary, the game is automatically executed with `./bin/fsm_example.bin`.

The Makefile also includes a `clean` rule to delete the compiled binary.

### 6. **Main (`main.c`)**
The `main.c` file contains the entry point for the program. It initialises game objects, sets up FSM states, handles events, and runs the game logic.

## How to Build and Run

1. **Install Dependencies**: Ensure you have `gcc` or a compatible C compiler installed.

2. **Build the Project**: Run the following command from the root directory of the project:

   ```bash
   make
   ```

   This will:
   - Compile the source files.
   - Link the object files to create the `fsm_example.bin` binary.
   - Run the resulting binary (`fsm_example.bin`).

3. **Clean Up**: To remove the compiled binary and object files, run:

   ```bash
   make clean
   ```

## How to Modify or Extend

You can modify or extend this starter kit in various ways:
- **Add New States**: Add new states to the FSM by extending the `State` enum and updating the state transition logic in `fsm.c`.
- **Create New Events**: Define new events in `events.h` and add corresponding behavior in the FSM.
- **Create New Behaviors**: Extend the `Player` or `NPC` behavior by adding more specific functions in `player.c` or `npc.c`.

Feel free to extend this framework to create a more complex game.


### Who do I talk to? ###

* muddygames