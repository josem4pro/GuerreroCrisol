# GuerreroCrisol

**El Crisol del Guerrero** - RL Training Environment for Combat AI

## Overview

GuerreroCrisol is an Unreal Engine 5 project designed as a reinforcement learning training environment for combat AI. The project features a modular architecture with three main modules:

1. **GuerreroCrisol** - Main game module
2. **CrisolCore** - Core gameplay systems (characters, game modes, types)
3. **CrisolEnemies** - Enemy AI and spawning systems

## Project Structure

```
GuerreroCrisol/
├── Source/
│   ├── GuerreroCrisol/          # Main game module
│   ├── CrisolCore/              # Core gameplay systems
│   │   ├── Public/
│   │   │   ├── Core/           # Module definitions
│   │   │   ├── Types/          # Data types and enums
│   │   │   ├── Characters/     # Character classes
│   │   │   ├── GameModes/      # Game mode classes
│   │   │   ├── Subsystems/     # Game subsystems
│   │   │   └── Components/     # Actor components
│   │   └── Private/            # Implementation files
│   └── CrisolEnemies/          # Enemy systems
│       ├── Public/
│       │   ├── Enemies/        # Enemy character classes
│       │   ├── AI/             # AI controllers and behaviors
│       │   └── Spawning/       # Spawn managers
│       └── Private/
├── Content/                     # Game assets
├── Config/                      # Configuration files
└── Plugins/                     # Third-party plugins
```

## Features

### Current Implementation

- **Modular Architecture**: Three separate modules for clean separation of concerns
- **Combat System**: Base combat stats, damage types, weapon types, and stance system
- **Player Character**: TerrarioPlayerCharacter with basic movement and combat actions
- **Game Mode**: TerrarioGameMode with training episode management
- **Enemy System**: BaseEnemy class with AI integration points
- **Training Metrics**: Built-in metrics tracking for RL training

### Planned Features

- Advanced combat mechanics (combos, parrying, special moves)
- Multiple enemy types with varied behaviors
- Procedural arena generation
- RL agent integration (Python API)
- Performance monitoring and analytics
- Blueprint integration for rapid prototyping

## Building the Project

### Prerequisites

- Unreal Engine 5.4 or later
- Visual Studio 2022 (Windows) or compatible C++ compiler
- 16GB+ RAM recommended
- Graphics card with Vulkan/DX12 support

### Linux Build

```bash
# Generate project files
/opt/UnrealEngine/Engine/Build/BatchFiles/Linux/GenerateProjectFiles.sh \
    -project="/home/jose/GAMES/GuerreroCrisol/GuerreroCrisol.uproject" \
    -game -engine

# Build the project
/opt/UnrealEngine/Engine/Build/BatchFiles/Linux/Build.sh \
    GuerreroCrisolEditor Linux Development \
    -project="/home/jose/GAMES/GuerreroCrisol/GuerreroCrisol.uproject"
```

### Windows Build

```bash
# Generate project files
GenerateProjectFiles.bat

# Open GuerreroCrisol.sln in Visual Studio
# Build solution (Ctrl+Shift+B)
```

## Configuration

### Game Configuration

Edit `Config/DefaultGame.ini` to modify:
- Project metadata
- Packaging settings
- Asset management

### Engine Configuration

Edit `Config/DefaultEngine.ini` to modify:
- Default game mode
- Rendering settings
- Physics settings

### Input Configuration

Edit `Config/DefaultInput.ini` to modify:
- Key bindings
- Input mappings
- Enhanced Input settings

## Modules

### GuerreroCrisol (Main)

Primary game module that coordinates between CrisolCore and CrisolEnemies.

**Dependencies**: CrisolCore, CrisolEnemies

### CrisolCore

Core gameplay systems including:
- **CrisolTypes**: Enums, structs, and data types
- **TerrarioPlayerCharacter**: Player character with combat
- **TerrarioGameMode**: Training episode management
- **Combat Stats**: Health, stamina, attack, defense

**Dependencies**: Engine, CoreUObject, EnhancedInput

### CrisolEnemies

Enemy AI and spawning systems:
- **BaseEnemy**: Base enemy character class
- **AI Controllers**: Behavior trees and blackboards
- **Spawn Managers**: Enemy spawning logic

**Dependencies**: CrisolCore, AIModule, NavigationSystem

## Development Guidelines

### Code Style

- Follow Unreal Engine coding standards
- Use `UPROPERTY()` for Blueprint exposure
- Add XML documentation comments
- Prefix classes: `A` (Actor), `U` (Object), `F` (Struct), `E` (Enum)

### Module Organization

- Keep public headers in `Public/`
- Keep implementations in `Private/`
- Use forward declarations where possible
- Minimize header dependencies

### Performance

- Use object pooling for frequent spawns
- Profile regularly with Unreal Insights
- Optimize tick functions (consider tick intervals)
- Use async loading for large assets

## Training Integration

The project is designed to support RL training through:

1. **Deterministic Environment**: Fixed random seeds, predictable physics
2. **Metrics Collection**: `FTrainingMetrics` struct tracks episode data
3. **Python API** (Planned): Remote control via network protocol
4. **Episode Management**: Start/stop/reset training episodes

## License

Copyright 2025 CrisolDev. All Rights Reserved.

## Contact

For questions or support, contact the development team.

---

**Generated**: 2025-11-14
**Version**: 0.1.0
**Engine**: Unreal Engine 5.4
