# RZX Fantasy Adventure

A 2D fantasy adventure RPG built with **C** and **raylib**.

Play as a brave Magic Knight with a Mage companion. Explore a fantasy world, use magical abilities, fight monsters, and prepare for powerful dragon boss battles.

> **Project status:** Early development. This repository currently contains the project overview; gameplay systems are planned and will be added step by step.

## Game Concept

- **Genre:** 2D Fantasy Adventure / Action RPG
- **Main hero:** Magic Knight (working concept)
- **Companion:** Mage (wizard)
- **Technology:** C, raylib
- **Target direction:** Desktop prototype first, with other platforms considered later

## Planned Features

- [ ] Player movement and basic animation
- [ ] Mage companion that follows the player
- [ ] Player health (HP) and mana (MP)
- [ ] Basic sword attack and magic projectile
- [ ] Enemies and combat system
- [ ] Experience and level progression
- [ ] Fantasy maps and exploration
- [ ] Dragon boss battle
- [ ] Sound effects and background music
- [ ] Save and load system

## Planned Controls

| Action | Keyboard |
|---|---|
| Move | WASD / Arrow Keys |
| Basic attack | Space |
| Magic ability | J |
| Special ability | K |
| Pause | Escape |

Controls may change during development.

## Technology

- **C** — game programming language
- **raylib** — graphics, input, audio, and game window library
- **CMake** — planned build system

## Getting Started

The game is not playable yet. Development setup instructions will be added when the initial source code and build configuration are committed.

To prepare a development environment, install:

1. A C compiler (such as GCC or Clang)
2. CMake
3. raylib

See the official resources:

- [raylib GitHub](https://github.com/raysan5/raylib)
- [raylib website](https://www.raylib.com/)
- [raylib examples](https://www.raylib.com/examples.html)
- [raylib cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)

## Project Structure

The source layout will be introduced as the game is implemented. The intended organization is:

```text
RZX-Fantasy-Adventure/
├── assets/
│   ├── images/
│   ├── audio/
│   └── fonts/
├── src/
│   ├── main.c
│   ├── player.c
│   ├── companion.c
│   └── game.c
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Development Roadmap

1. Create the raylib window and game loop.
2. Add player movement and collision.
3. Add the Mage companion and follow behavior.
4. Add HP, mana, and the first magic attack.
5. Add enemies and the first test level.
6. Expand the world and introduce the dragon boss.

## Contributing

This project is in its early development stage. Suggestions, bug reports, and contributions are welcome.

## License

This project is intended to use the MIT License. A license file will be added to the repository.
